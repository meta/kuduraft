---
name: protocol-changes-and-tla-models
metadata:
  oncalls: ['mysql_rap']
  strict: true
  apply_to_path: 'fbcode/kudu/consensus/((leader_election|quorum_util|raft_consensus|consensus_meta|consensus_queue|peer_manager|persistent_vars)[^/]*\.(cc|h)|types/(last_known_leader|previous_vote|vote_request|vote_response|voter_context|candidate_context)[^/]*\.h|(metadata|consensus|persistent_vars)\.proto)$'
---

# Election and quorum changes and the FlexiRaft TLA+ models

MySQL Raft keeps bounded TLA+ models of FlexiRaft in `fbcode/mysql_raft/tla/`.
`models/dynamic/` matches the deployed policy (majority-of-majorities voting
off); `models/mom/` is the experimental majority-of-majorities direction.
Known bugs are kept as seeded negative controls: a config that reproduces the
bug, run with `expectation = "violation"`, next to the corrected config. For
example, `dynamic_prune_bug` and `dynamic_prune_correct` in
`fbcode/mysql_raft/tla/BUCK` reproduce S476132 (prune boundary).

## Flag

When the change alters the protocol itself:

- who may vote, how votes are counted, or which candidate may win an election;
- what counts as a commit or data quorum, including region and
  majority-of-majorities rules;
- voter roles, membership changes, last-known-leader or vote history.

…and the diff does not touch `fbcode/mysql_raft/tla/models/`, ask whether
`models/dynamic/` needs an update, and whether
`buck test fbcode//mysql_raft/tla:tla_fast_tests` passes. For a safety-rule
change, ask for `tla_ci_tests`, which adds the CPU-heavy history and recovery-epoch suites (`tla_tests` also runs `tla_exhaustive_tests`). If the
change fixes an incident-class bug, ask whether a seeded bug config with a
`_bug`/`_correct` pair belongs in `tla/BUCK`.

Severity: Advice, unless the change alters a safety rule (what counts as a
quorum, or which candidate can win). Then Warning, and name the safety rule
that changed.

Suggested comment: "This changes <election | quorum | membership> behavior.
The FlexiRaft TLA+ models in `fbcode/mysql_raft/tla/` aren't updated in this
diff. Does `models/dynamic/` still match, and does `tla_fast_tests` pass?"

## Do not flag

- Logging, metrics, refactors and renames that keep the same decisions.
- Bookkeeping of commit or replication watermarks that doesn't change which
  entries satisfy a commit quorum (see `monotonic-watermarks.md` for those).
- RPC plumbing, timeouts and retry tuning that don't change which messages
  count toward a vote or a commit.
- Test-only changes.

Removing a membership or voter-role validation counts as a protocol change: it
changes which configurations the cluster accepts.

The models are bounded. A passing TLC run supports a change; it never proves
it, and does not replace unit, MTR or integration tests.
