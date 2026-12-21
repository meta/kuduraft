// (c) Meta Platforms, Inc. and affiliates. Confidential and proprietary.

#include "kudu/security/tls_context.h"

#include <sys/socket.h>
#include <csignal>
#include <string>
#include <thread>

#include <gflags/gflags.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <openssl/evp.h>
#include <openssl/x509.h>

#include "kudu/security/cert.h"
#include "kudu/security/crypto.h"
#include "kudu/security/security-test-util.h"
#include "kudu/security/tls_handshake.h"
#include "kudu/util/net/socket.h"
#include "kudu/util/status.h"
#include "kudu/util/test_macros.h"
#include "kudu/util/test_util.h"

using std::string;
using ::testing::HasSubstr;
using ::testing::StartsWith;

namespace kudu {
namespace security {

class TlsContextTest : public KuduTest {
 protected:
  void SetUp() override {
    KuduTest::SetUp();
    ASSERT_OK(generateSelfSignedCaForTests(&caKey_, &caCert_));
    ASSERT_OK(tlsContext_.init());
  }

  static void expectCertDescription(const string& certInfo) {
    EXPECT_THAT(certInfo, StartsWith("CERT subject="));
    EXPECT_THAT(certInfo, HasSubstr(", issuer="));
    EXPECT_THAT(certInfo, HasSubstr(", notAfterDays="));
    EXPECT_THAT(certInfo, HasSubstr(", notAfterSeconds="));
    EXPECT_THAT(certInfo, HasSubstr(", notBeforeDays="));
    EXPECT_THAT(certInfo, HasSubstr(", notBeforeSeconds="));
  }

  PrivateKey caKey_;
  Cert caCert_;
  TlsContext tlsContext_;
};

TEST_F(TlsContextTest, DumpServerCertInfoWithoutCert) {
  ASSERT_OK(
      configureTlsContext(PkiConfig::None, caCert_, caKey_, &tlsContext_));
  string certInfo;
  EXPECT_TRUE(tlsContext_.dumpServerCertInfo(certInfo).IsNotFound());
  EXPECT_TRUE(certInfo.empty());
}

TEST_F(TlsContextTest, DumpServerCertInfoSelfSigned) {
  ASSERT_OK(configureTlsContext(
      PkiConfig::SelfSigned, caCert_, caKey_, &tlsContext_));
  string certInfo;
  ASSERT_OK(tlsContext_.dumpServerCertInfo(certInfo));
  expectCertDescription(certInfo);
}

TEST_F(TlsContextTest, DumpServerCertInfoSigned) {
  ASSERT_OK(
      configureTlsContext(PkiConfig::Signed, caCert_, caKey_, &tlsContext_));
  string certInfo;
  ASSERT_OK(tlsContext_.dumpServerCertInfo(certInfo));
  expectCertDescription(certInfo);
  // adoptSignedCert() replaced the self-signed cert: the issuer is the CA.
  EXPECT_THAT(certInfo, HasSubstr(", issuer=" + caCert_.subjectName() + ","));
}

TEST_F(TlsContextTest, DumpServerCertInfoExternallySigned) {
  ASSERT_OK(configureTlsContext(
      PkiConfig::ExternallySigned, caCert_, caKey_, &tlsContext_));
  string certInfo;
  ASSERT_OK(tlsContext_.dumpServerCertInfo(certInfo));
  expectCertDescription(certInfo);
}

namespace {

// Build a 2048-bit self-signed X.509 cert directly (without X509_REQ) so
// TLS 1.3 sslHandshake() tests run on both OpenSSL 1.1.1 and OpenSSL 3.5.x.
void makeSelfSignedCertAndKey(Cert* cert, PrivateKey* key) {
  ASSERT_OK(generatePrivateKey(2048, key));
  auto x509 = sslMakeUnique<X509>(X509_new());
  ASSERT_NE(x509, nullptr);
  ASSERT_EQ(X509_set_version(x509.get(), 2), 1);
  ASSERT_EQ(ASN1_INTEGER_set(X509_get_serialNumber(x509.get()), 1), 1);
  ASSERT_NE(X509_gmtime_adj(X509_get_notBefore(x509.get()), -60), nullptr);
  ASSERT_NE(X509_gmtime_adj(X509_get_notAfter(x509.get()), 3600), nullptr);
  ASSERT_EQ(X509_set_pubkey(x509.get(), key->getRawData()), 1);
  X509_NAME* name = X509_get_subject_name(x509.get());
  ASSERT_EQ(
      X509_NAME_add_entry_by_txt(
          name,
          "CN",
          MBSTRING_ASC,
          reinterpret_cast<const unsigned char*>("localhost"),
          -1,
          -1,
          0),
      1);
  ASSERT_EQ(X509_set_issuer_name(x509.get(), name), 1);
  ASSERT_GT(X509_sign(x509.get(), key->getRawData(), EVP_sha256()), 0);
  STACK_OF(X509)* stack = sk_X509_new_null();
  ASSERT_NE(stack, nullptr);
  ASSERT_GT(sk_X509_push(stack, x509.release()), 0);
  cert->adoptRawData(stack);
}

void runTls13SocketHandshake(const std::string& groupsFlag) {
  std::signal(SIGPIPE, SIG_IGN);
  gflags::FlagSaver flagSaver;
  FLAGS_rpc_tls_groups = groupsFlag;

  Cert serverCert;
  PrivateKey serverKey;
  ASSERT_NO_FATAL_FAILURE(makeSelfSignedCertAndKey(&serverCert, &serverKey));

  TlsContext clientCtx;
  TlsContext serverCtx;
  ASSERT_OK(clientCtx.init());
  ASSERT_OK(serverCtx.init());
  ASSERT_OK(serverCtx.addTrustedCertificateUnlocked(serverCert));
  ASSERT_OK(serverCtx.useCertificateAndKeyUnlocked(serverCert, serverKey));

  TlsHandshake client;
  TlsHandshake server;
  ASSERT_OK(clientCtx.initiateHandshake(TlsHandshakeType::Client, &client));
  ASSERT_OK(serverCtx.initiateHandshake(TlsHandshakeType::Server, &server));
  client.setVerificationMode(TlsVerificationMode::VerifyNone);
  server.setVerificationMode(TlsVerificationMode::VerifyNone);

  int fds[2];
  ASSERT_EQ(socketpair(AF_UNIX, SOCK_STREAM, 0, fds), 0);
  auto clientSock = std::make_unique<Socket>(fds[0]);
  auto serverSock = std::make_unique<Socket>(fds[1]);

  Status serverStatus;
  std::thread serverThread([&]() {
    serverStatus = server.sslHandshake(&serverSock, /*isServer=*/true);
  });
  Status clientStatus = client.sslHandshake(&clientSock, /*isServer=*/false);
  serverThread.join();

  ASSERT_OK(clientStatus);
  ASSERT_OK(serverStatus);
}

} // namespace

TEST(TlsGroupsTest, DefaultPinsClassicalAndInvalidFallsBackSafely) {
  // Default empty flag preserves 1.1.1 defaults and pins classical groups on
  // OpenSSL 3.5.x (so ML-KEM is NOT negotiated even over TLS 1.3).
  const uint64_t totalBefore = TlsHandshake::totalHandshakes();
  const uint64_t pqcBefore = TlsHandshake::pqcHandshakes();
  ASSERT_NO_FATAL_FAILURE(runTls13SocketHandshake(""));
  EXPECT_EQ(TlsHandshake::totalHandshakes(), totalBefore + 2);
  EXPECT_EQ(TlsHandshake::pqcHandshakes(), pqcBefore);

  // Unknown group degrades cleanly to classical groups without failing init().
  const uint64_t totalBeforeFallback = TlsHandshake::totalHandshakes();
  const uint64_t pqcBeforeFallback = TlsHandshake::pqcHandshakes();
  ASSERT_NO_FATAL_FAILURE(
      runTls13SocketHandshake("INVALID_GROUP_DOES_NOT_EXIST"));
  EXPECT_EQ(TlsHandshake::totalHandshakes(), totalBeforeFallback + 2);
  EXPECT_EQ(TlsHandshake::pqcHandshakes(), pqcBeforeFallback);

#if OPENSSL_VERSION_NUMBER >= 0x30500000L
  // Positive control on OpenSSL 3.5+: explicit hybrid PQC group list negotiates
  // X25519MLKEM768 over TLS 1.3 and increments pqcHandshakes() on both sides.
  const uint64_t totalBeforePqc = TlsHandshake::totalHandshakes();
  const uint64_t pqcBeforePqc = TlsHandshake::pqcHandshakes();
  ASSERT_NO_FATAL_FAILURE(
      runTls13SocketHandshake("X25519MLKEM768:X25519:P-256"));
  EXPECT_EQ(TlsHandshake::totalHandshakes(), totalBeforePqc + 2);
  EXPECT_EQ(TlsHandshake::pqcHandshakes(), pqcBeforePqc + 2);
#endif
}

TEST(TlsSocketTest, RecvAfterUncleanPeerCloseReturnsEconnreset) {
  std::signal(SIGPIPE, SIG_IGN);
  Cert serverCert;
  PrivateKey serverKey;
  ASSERT_NO_FATAL_FAILURE(makeSelfSignedCertAndKey(&serverCert, &serverKey));

  TlsContext clientCtx;
  TlsContext serverCtx;
  ASSERT_OK(clientCtx.init());
  ASSERT_OK(serverCtx.init());
  ASSERT_OK(serverCtx.addTrustedCertificateUnlocked(serverCert));
  ASSERT_OK(serverCtx.useCertificateAndKeyUnlocked(serverCert, serverKey));

  TlsHandshake client;
  TlsHandshake server;
  ASSERT_OK(clientCtx.initiateHandshake(TlsHandshakeType::Client, &client));
  ASSERT_OK(serverCtx.initiateHandshake(TlsHandshakeType::Server, &server));
  client.setVerificationMode(TlsVerificationMode::VerifyNone);
  server.setVerificationMode(TlsVerificationMode::VerifyNone);

  int fds[2];
  ASSERT_EQ(socketpair(AF_UNIX, SOCK_STREAM, 0, fds), 0);
  auto clientSock = std::make_unique<Socket>(fds[0]);
  auto serverSock = std::make_unique<Socket>(fds[1]);

  Status serverStatus;
  std::thread serverThread([&]() {
    serverStatus = server.sslHandshake(&serverSock, /*isServer=*/true);
  });
  Status clientStatus = client.sslHandshake(&clientSock, /*isServer=*/false);
  serverThread.join();
  ASSERT_OK(clientStatus);
  ASSERT_OK(serverStatus);

  // Close the server's raw fd without sending TLS close_notify.
  ::close(serverSock->release());

  uint8_t buf[64];
  int32_t nread = 0;
  Status recvStatus;
  do {
    recvStatus = clientSock->recv(buf, sizeof(buf), &nread);
  } while (recvStatus.ok() && nread == 0);
  ASSERT_TRUE(recvStatus.IsNetworkError()) << recvStatus.ToString();
  EXPECT_EQ(recvStatus.posixCode(), ECONNRESET) << recvStatus.ToString();
}

} // namespace security
} // namespace kudu
