// Copyright 2011 Google Inc. All Rights Reserved.
//
// Contains the legacy Bob Jenkins Lookup2-based hashing routines. These need to
// always return the same results as their values have been recorded in various
// places and cannot easily be updated.
//
// Original Author: Sanjay Ghemawat
//
// This is based on Bob Jenkins newhash function
// see: http://burtleburtle.net/bob/hash/evahash.html
// According to http://burtleburtle.net/bob/c/lookup2.c,
// his implementation is public domain.
//
// The implementation here is backwards compatible with the google1
// implementation.  The google1 implementation used a 'signed char *'
// to load words from memory a byte at a time.  See gwshash.cc for an
// implementation that is compatible with Bob Jenkins' lookup2.c.

#include "kudu/gutil/hash/jenkins.h"

#include <cstdint>

#include <glog/logging.h>

#include "kudu/gutil/hash/jenkins_lookup2.h"
#include "kudu/gutil/port.h"

static inline uint32_t char2Unsigned(char c) {
  return static_cast<uint32_t>(static_cast<unsigned char>(c));
}

ATTRIBUTE_NO_SANITIZE_INTEGER
uint32_t hash32StringWithSeed(const char* s, uint32_t len, uint32_t c) {
  uint32_t a, b;
  uint32_t keyLen;

  a = b = 0x9e3779b9UL; // the golden ratio; an arbitrary value

  keyLen = len;
  if (keyLen >= 4 * sizeof(a)) {
    uint32_t word32AtOffset0 = google1At(s);
    do {
      a += word32AtOffset0;
      b += google1At(s + sizeof(a));
      c += google1At(s + sizeof(a) * 2);
      s += 3 * sizeof(a);
      word32AtOffset0 = google1At(s);
      mix(a, b, c);
      keyLen -= 3 * static_cast<uint32_t>(sizeof(a));
    } while (keyLen >= 4 * sizeof(a));
    if (keyLen >= 3 * sizeof(a)) {
      a += word32AtOffset0;
      b += google1At(s + sizeof(a));
      c += google1At(s + sizeof(a) * 2);
      s += 3 * sizeof(a);
      mix(a, b, c);
      keyLen -= 3 * static_cast<uint32_t>(sizeof(a));
      DCHECK_LT(keyLen, sizeof(a));
      c += len;
      // clang-format off
      switch (keyLen) { // deal with rest.
        case 3: a += char2Unsigned(s[2]) << 16; [[fallthrough]];
        case 2: a += char2Unsigned(s[1]) <<  8; [[fallthrough]];
        case 1: a += char2Unsigned(s[0]);
      }
      // clang-format on
    } else {
      DCHECK(sizeof(a) <= keyLen && keyLen < 3 * sizeof(a));
      c += len;
      // clang-format off
      switch (keyLen) { // deal with rest.
        case 11: c += char2Unsigned(s[10]) << 24; [[fallthrough]];
        case 10: c += char2Unsigned(s[ 9]) << 16; [[fallthrough]];
        case 9:  c += char2Unsigned(s[ 8]) <<  8; [[fallthrough]];
        case 8:
          b += google1At(s + 4);
          a += word32AtOffset0;
          break;
        case 7: b += char2Unsigned(s[6]) << 16; [[fallthrough]];
        case 6: b += char2Unsigned(s[5]) <<  8; [[fallthrough]];
        case 5: b += char2Unsigned(s[4]);       [[fallthrough]];
        case 4:
          a += word32AtOffset0;
          break;
      }
      // clang-format on
    }
  } else {
    if (keyLen >= 3 * sizeof(a)) {
      a += google1At(s);
      b += google1At(s + sizeof(a));
      c += google1At(s + sizeof(a) * 2);
      s += 3 * sizeof(a);
      mix(a, b, c);
      keyLen -= 3 * static_cast<uint32_t>(sizeof(a));
    }
    c += len;
    // clang-format off
    switch (keyLen) { // deal with rest.
      case 11: c += char2Unsigned(s[10]) << 24; [[fallthrough]];
      case 10: c += char2Unsigned(s[ 9]) << 16; [[fallthrough]];
      case 9:  c += char2Unsigned(s[ 8]) <<  8; [[fallthrough]];
      case 8:
        b += google1At(s + 4);
        a += google1At(s);
        break;
      case 7: b += char2Unsigned(s[6]) << 16; [[fallthrough]];
      case 6: b += char2Unsigned(s[5]) <<  8; [[fallthrough]];
      case 5: b += char2Unsigned(s[4]);       [[fallthrough]];
      case 4:
        a += google1At(s);
        break;
      case 3: a += char2Unsigned(s[2]) << 16; [[fallthrough]];
      case 2: a += char2Unsigned(s[1]) <<  8; [[fallthrough]];
      case 1: a += char2Unsigned(s[0]);
    }
    // clang-format on
  }
  mix(a, b, c);
  return c;
}
