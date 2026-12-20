---
name: monotonic-watermarks
metadata:
  oncalls: ['mysql_rap']
  strict: true
  apply_to_path: 'fbcode/kudu/consensus/.*\.(cc|h)$'
  apply_to_content: '(committed_index|all_replicated_index|region_durable_index|majority_replicated_index|last_committed|preceding_id|[Pp]recedingId|lastReceived|last_received|watermark)'
---

# Follower watermarks never move backward

A follower's committed index, and any other watermark derived from what is
already durable, must only move forward. A leader can legitimately advertise a
lower value than the follower holds: a new leader that has not yet committed in
its own term, or an empty heartbeat whose preceding id is below the follower's
committed index. Code that copies the leader's value without a guard lets the
follower's watermark rewind.

In S673106, `updateFollowerWatermarks` assigned the leader's committed index
unconditionally. After a chained dead-primary failover, a follower reported a
committed index of 0; the leader's divergence repair (`nextIndex = committed +
1`) then reached into garbage-collected log, and the follower became
unrecoverable. The fix was D108224518.

## Flag

- An assignment to a follower-side committed, replicated or durable watermark
  from a value received from a peer, without `std::max` or an explicit
  "only if greater" check.
- A heartbeat or append request whose preceding id comes from the leader's last
  appended entry instead of the id recorded for that peer (D102642700). A first
  probe to a peer with no recorded state is fine.
- A new watermark field that is reported back to the leader and used to choose
  where to resume or repair, without a comment at its declaration saying
  whether it is monotonic.

BAD (before D108224518):

```cpp
queueState_.committed_index = committed_index;
```

GOOD:

```cpp
queueState_.committed_index =
    std::max(queueState_.committed_index, committed_index);
```

Suggested comment: "This copies a peer-supplied watermark without a
monotonic guard. A new leader or an empty heartbeat can advertise a lower
value (S673106). Use `std::max`, or explain why this value may go backward."

## Do not flag

- Initialisation and reset paths that run before the peer has any state, such
  as setting watermarks to 0 when a queue is created.
- The leader setting its own committed index from its local log when it starts
  a term, where the value comes from local state, not from a peer message.
- Values that may go down, such as `all_replicated_index` in
  `updateFollowerWatermarks`, as long as nothing uses them to choose where to
  resume or repair.
- Existing assignments that the diff doesn't change.
