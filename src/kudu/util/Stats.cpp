// (c) Meta Platforms, Inc. and affiliates. Confidential and proprietary.

#include "kudu/util/Stats.h"

namespace kudu {

DEFINE_dynamic_timeseries(
    kuduCheckViolations,
    "kudu_check_violations.{}.count",
    facebook::fb303::ExportType::COUNT);

DEFINE_timeseries(
    raftDirectDecompressions,
    "raft_direct_decompressions",
    facebook::fb303::SUM);

// ---- raft_consensus.cc: existing timeseries (converted to dynamic) ----

DEFINE_dynamic_timeseries(
    raftLogTruncationCounter,
    "{}.raft_log_truncation_counter",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    followerMemoryPressureRejections,
    "{}.follower_memory_pressure_rejections",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftProxyNumRequestsReceived,
    "{}.raft_proxy_num_requests_received",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftProxyNumRequestsSuccess,
    "{}.raft_proxy_num_requests_success",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftProxyNumRequestsUnknownDest,
    "{}.raft_proxy_num_requests_unknown_dest",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftProxyNumRequestsLogReadTimeout,
    "{}.raft_proxy_num_requests_log_read_timeout",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftProxyNumRequestsHopsRemainingExhausted,
    "{}.raft_proxy_num_requests_hops_remaining_exhausted",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftNumFailedElections,
    "{}.raft_num_failed_elections",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftNumLeaderHeartbeatReceived,
    "{}.raft_num_leader_heartbeat_received",
    facebook::fb303::ExportType::SUM);

// ---- raft_consensus.cc: gauges ----

DEFINE_dynamic_quantile_stat(
    raftTerm,
    "{}.raft_term",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_quantile_stat(
    failedElectionsSinceStableLeader,
    "{}.failed_elections_since_stable_leader",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

// ---- consensus_queue.cc: gauges ----

DEFINE_dynamic_quantile_stat(
    majorityDoneOps,
    "{}.majority_done_ops",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_quantile_stat(
    inProgressOps,
    "{}.in_progress_ops",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_quantile_stat(
    opsBehindLeader,
    "{}.ops_behind_leader",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_quantile_stat(
    availableCommitPeers,
    "{}.available_commit_peers",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_quantile_stat(
    availableLeaderLeaseGrantors,
    "{}.available_leader_lease_grantors",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_timeseries(
    datalossBoundTicks,
    "{}.dataloss_bound_ticks.{}",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    datalossBoundReasonTicks,
    "{}.dataloss_bound_reason_ticks.{}",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_quantile_stat(
    datalossBoundOpsBehind,
    "{}.dataloss_bound_ops_behind",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_quantile_stat(
    datalossBoundBytesBehind,
    "{}.dataloss_bound_bytes_behind",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_quantile_stat(
    datalossBoundHeadroomPct,
    "{}.dataloss_bound_headroom_pct",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_quantile_stat(
    datalossBoundBootstrapMs,
    "{}.dataloss_bound_bootstrap_ms",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_timeseries(
    datalossBoundReconstructFailures,
    "{}.dataloss_bound_reconstruct_failures",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_quantile_stat(
    datalossBoundQualifyingPeers,
    "{}.dataloss_bound_qualifying_peers",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_timeseries(
    datalossBoundDecisions,
    "{}.dataloss_bound_decisions.{}.{}",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    datalossBoundEstimatedPayloadBytes,
    "{}.dataloss_bound_estimated_payload_bytes",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    datalossBoundActualPayloadBytes,
    "{}.dataloss_bound_actual_payload_bytes",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    datalossBoundBypassWrites,
    "{}.dataloss_bound_bypass_writes.{}",
    facebook::fb303::ExportType::SUM);

// ---- consensus_queue.cc: counters ----

DEFINE_dynamic_timeseries(
    checkQuorumRuns,
    "{}.check_quorum_runs",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    checkQuorumFailures,
    "{}.check_quorum_failures",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    corruptionCacheDrops,
    "{}.corruption_cache_drops",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    singleCorruptionCacheDrops,
    "{}.single_corruption_cache_drops",
    facebook::fb303::ExportType::SUM);

// ---- log_cache.cc: gauges ----

DEFINE_dynamic_quantile_stat(
    logCacheNumOps,
    "{}.log_cache_num_ops",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_quantile_stat(
    logCacheSize,
    "{}.log_cache_size_bytes",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_quantile_stat(
    logCacheMsgSize,
    "{}.log_cache_msg_size_bytes",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

// ---- log_cache.cc: counters ----

DEFINE_dynamic_timeseries(
    logCacheCompressedPayloadSize,
    "{}.log_cache_compressed_payload_size_bytes",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    logCachePayloadSize,
    "{}.log_cache_payload_size_bytes",
    facebook::fb303::ExportType::SUM);

// ---- consensus_peers.cc: counter ----

DEFINE_dynamic_timeseries(
    raftRpcTokenNumResponseMismatches,
    "{}.raft_rpc_token_num_response_mismatches",
    facebook::fb303::ExportType::SUM);

// ---- log_index.cc: counter ----

DEFINE_dynamic_timeseries(
    logIndexChunkMmapForRead,
    "{}.log_index_chunk_mmap_for_read",
    facebook::fb303::ExportType::SUM);

// ---- cache_metrics.cc: counters ----

DEFINE_dynamic_timeseries(
    blockCacheInserts,
    "{}.block_cache_inserts",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    blockCacheLookups,
    "{}.block_cache_lookups",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    blockCacheEvictions,
    "{}.block_cache_evictions",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    blockCacheMisses,
    "{}.block_cache_misses",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    blockCacheMissesCaching,
    "{}.block_cache_misses_caching",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    blockCacheHits,
    "{}.block_cache_hits",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    blockCacheHitsCaching,
    "{}.block_cache_hits_caching",
    facebook::fb303::ExportType::SUM);

// ---- RaftInterface.cpp: histogram ----

DEFINE_dynamic_quantile_stat(
    leaderReplicateLatency,
    "{}.leader_replicate_latency_us",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

// ---- Process-level gauges (polled every 60s via FunctionScheduler) ----
// Single sample per window, so timeseries with AVG (not quantile stat).

DEFINE_dynamic_timeseries(
    spinlockContentionTime,
    "{}.spinlock_contention_time_us",
    facebook::fb303::ExportType::AVG);

DEFINE_dynamic_timeseries(
    cpuUtime,
    "{}.cpu_utime_ms",
    facebook::fb303::ExportType::AVG);

DEFINE_dynamic_timeseries(
    cpuStime,
    "{}.cpu_stime_ms",
    facebook::fb303::ExportType::AVG);

DEFINE_dynamic_timeseries(
    voluntaryContextSwitches,
    "{}.voluntary_context_switches",
    facebook::fb303::ExportType::AVG);

DEFINE_dynamic_timeseries(
    involuntaryContextSwitches,
    "{}.involuntary_context_switches",
    facebook::fb303::ExportType::AVG);

// ---- thread.cc: gauges (bumped at thread create/destroy sites) ----

DEFINE_dynamic_quantile_stat(
    threadsStarted,
    "{}.threads_started",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_quantile_stat(
    threadsRunning,
    "{}.threads_running",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

// ---- rpc/reactor.cc: histograms ----

DEFINE_dynamic_quantile_stat(
    reactorLoadPercent,
    "{}.reactor_load_percent",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

DEFINE_dynamic_quantile_stat(
    reactorActiveLatencyUs,
    "{}.reactor_active_latency_us",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

// ---- rpc/inbound_call.cc: histogram ----

DEFINE_dynamic_quantile_stat(
    rpcIncomingQueueTimeUs,
    "{}.rpc_incoming_queue_time_us",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

// ---- rpc/inbound_call.cc: histogram (tags = service name, method name) ----

DEFINE_dynamic_quantile_stat(
    handlerLatency,
    "{}.{}.handler_latency_us",
    facebook::fb303::ExportTypeConsts::kCountAvg,
    kRaftQuantiles,
    facebook::fb303::SlidingWindowPeriodConsts::kOneMin);

// ---- rpc/connection.cc: counter ----

DEFINE_dynamic_timeseries(
    timeoutConnectionKill,
    "{}.timeout_connection_kill",
    facebook::fb303::ExportType::SUM);

// ---- mysql_raft/log/TruncatedBinlogArchiver.cpp: counters ----

DEFINE_dynamic_timeseries(
    truncatedBinlogArchive,
    "truncated_binlog_archive.{}",
    facebook::fb303::ExportType::SUM);

// ---- mysql_raft: Raft end-to-end binlog checksum (kRaftChecksumStatsTag) ----

// Leader, per event of a payload that stored checksums, with verification on:
// each event counts in header_checks or missing_events, and header_mismatches
// is the failing subset of header_checks. full_event_checks compare the CRC of
// the bytes with the one built from the stored checksums, in WARNING and
// ENABLE.
DEFINE_dynamic_timeseries(
    raftChecksumHeaderChecks,
    "{}.header_checks",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftChecksumHeaderMismatches,
    "{}.header_mismatches",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftChecksumMissingEvents,
    "{}.missing_events",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftChecksumFullEventChecks,
    "{}.full_event_checks",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftChecksumFullEventMismatches,
    "{}.full_event_mismatches",
    facebook::fb303::ExportType::SUM);

// Leader: transactions that stored no checksums while verification is on. They
// are sent unchecked.
DEFINE_dynamic_timeseries(
    raftChecksumUnavailableTrxs,
    "{}.unavailable_trxs",
    facebook::fb303::ExportType::SUM);

// Leader, per payload (transaction, rotation, no-op or config change): those
// with a mismatch, and those rejected for it in ENABLE or ENABLE_HEADERS_ONLY,
// each of which steps the leader down.
DEFINE_dynamic_timeseries(
    raftChecksumMismatchPayloads,
    "{}.mismatch_payloads",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftChecksumRejectedPayloads,
    "{}.rejected_payloads",
    facebook::fb303::ExportType::SUM);

// Follower verify-before-append. The leader resends a rejected entry on every
// heartbeat and the follower verifies each delivery again, so these recount on
// retries. received_checks are event CRC checks and received_mismatches the
// failing subset; received_corrupt_append_attempts are rejected deliveries,
// including events too corrupt to parse, whose CRC isn't checked.
DEFINE_dynamic_timeseries(
    raftChecksumReceivedChecks,
    "{}.received_checks",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftChecksumReceivedMismatches,
    "{}.received_mismatches",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftChecksumReceivedCorruptAppendAttempts,
    "{}.received_corrupt_append_attempts",
    facebook::fb303::ExportType::SUM);

// Leader, per payload it refuses to replicate because its IO cache can't be
// framed. incomplete_reads: reading the cache stopped before its end, as on a
// read or seek error, or the cache ended inside an event header; with
// rpl_raft_reject_incomplete_io_cache_reads OFF, one whose read stopped at an
// event boundary is counted but not refused by this check.
// invalid_event_lengths: an event's length is shorter than its header, above
// the maximum, or past the end of the cache, as when the cache ends inside an
// event body; or a field length in a config change's Metadata event doesn't
// fit. A refused payload counts once here. Events checked before the refusal
// still count above, and if one mismatched, the payload also counts as a
// mismatch, and as a rejection in a mode that rejects mismatches. Not counted:
// a failed read of the GTID, Metadata or config-change event at the start of
// the cache, including a cache that ends inside its first event header or the
// one after the GTID event, and other serialization errors, such as a failed
// allocation.
DEFINE_dynamic_timeseries(
    raftChecksumIncompleteReads,
    "{}.incomplete_reads",
    facebook::fb303::ExportType::SUM);

DEFINE_dynamic_timeseries(
    raftChecksumInvalidEventLengths,
    "{}.invalid_event_lengths",
    facebook::fb303::ExportType::SUM);

} // namespace kudu
