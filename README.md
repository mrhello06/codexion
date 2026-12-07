*This project has been created as part of the 42 curriculum by anhambar.*

# Codexion

## Description

Codexion is a concurrency simulation written in C with POSIX threads. A number
of coders sit around a circular co-working hub. There are as many USB dongles
as coders, one between each pair of neighbours. To compile, a coder needs two
dongles at the same time (left and right). After compiling, the coder debugs,
then refactors, then tries to compile again.

The goal is to share the dongles so that nobody burns out: a coder burns out if
they do not *start* a compile within `time_to_burnout` ms of the start of their
previous compile (or of the simulation).

The program stops when a coder burns out, or when every coder has compiled at
least `number_of_compiles_required` times.

Main features:

- one thread per coder, plus a separate monitor thread for burnout detection;
- one mutex per dongle, plus a mandatory dongle cooldown after each release;
- a hand-written binary heap (priority queue) used to arbitrate dongles with
  two schedulers: `fifo` (arrival order) and `edf` (earliest deadline first,
  deadline = last compile start + `time_to_burnout`, ties broken by coder id);
- serialized logs (no two messages are ever mixed on one line).

## Instructions

### Compilation

```
make        # builds ./codexion with cc -Wall -Wextra -Werror -pthread
make clean  # removes object and dependency files
make fclean # also removes the binary
make re     # fclean + all
```

### Execution

```
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

All eight arguments are mandatory. Times are in milliseconds. `scheduler` must
be exactly `fifo` or `edf`. Negative numbers, non-integers, a value of 0 for
`number_of_coders` or `number_of_compiles_required`, or any other scheduler are
rejected with an error on stderr.

Examples:

```
./codexion 1 800 200 200 200 10 0 fifo      # single coder: must burn out near 800
./codexion 5 2000 200 200 200 10 0 fifo     # feasible: stops after 10 compiles each
./codexion 5 2000 200 200 200 7 0 edf       # feasible with edf
./codexion 5 3000 200 200 200 10 400 fifo   # cooldown check
```

Log format (one line per state change):

```
<timestamp_in_ms> <coder_number> has taken a dongle
<timestamp_in_ms> <coder_number> is compiling
<timestamp_in_ms> <coder_number> is debugging
<timestamp_in_ms> <coder_number> is refactoring
<timestamp_in_ms> <coder_number> burned out
```

### Checking for races and leaks

```
valgrind --leak-check=full ./codexion 5 2000 200 200 200 2 0 fifo
valgrind --tool=helgrind ./codexion 5 2000 200 200 200 2 0 edf
cc -g -fsanitize=thread -pthread *.c -o codexion_tsan && ./codexion_tsan 5 2000 200 200 200 3 0 edf
```

## Resources

- `man 3 pthread_create`, `pthread_mutex_lock`, `pthread_cond_wait`,
  `pthread_cond_broadcast`, `gettimeofday`, `usleep`
- E. W. Dijkstra, *Hierarchical ordering of sequential processes* (dining philosophers)
- E. G. Coffman et al., *System Deadlocks* (1971): the four deadlock conditions
- T. H. Cormen et al., *Introduction to Algorithms*: binary heaps and priority queues
- Valgrind manual: Helgrind and DRD thread error detectors
- ThreadSanitizer documentation (Clang/GCC `-fsanitize=thread`)

### Use of AI

Reviewing the code against the subject, writing
     test scripts, drafting this README. Help in writing and fixing the code, understanding and fixing unusual bugs and rare and unnoticable edge cases.

## Blocking cases handled

- **Deadlock prevention (Coffman's conditions).**
  - *Hold and wait* is avoided: a coder is only granted its pair of dongles when
    both are free and out of cooldown, and the grant (marking both dongles as
    taken) is made atomically under the heap mutex. A coder never holds one
    dongle while waiting for the other.
  - *Circular wait* is avoided: the two dongle mutexes are always locked in the
    order of their addresses, whatever the coder id, so the circular table can
    never form a lock cycle.
- **Starvation prevention.** Waiting coders are ordered by a heap. With `fifo`
  the oldest request is served first. With `edf` the coder closest to burning
  out is served first, with the coder id as a deterministic tie-breaker. A coder
  is also made to wait if a higher-priority neighbour that shares a dongle with
  it could take its dongles right now, so a lower-priority coder cannot slip in
  front of it.
- **Dongle cooldown.** Each dongle has a `cooldown_until` timestamp, set when it
  is released. A dongle is only considered ready when it is free and the current
  time is past that timestamp. A waiting coder sleeps until the cooldown ends
  (timed polling) when that is the only thing blocking it, and otherwise waits
  on the condition variable.
- **Single coder.** With one coder there is one dongle but two are needed. The
  coder waits forever and the monitor reports the burnout at `time_to_burnout`.
- **Precise burnout detection.** A separate monitor thread checks every coder
  roughly every millisecond. It compares the time since the coder's last compile
  start with `time_to_burnout`, ignoring coders that already did all their
  compiles. The burnout line is printed within a few milliseconds of the
  deadline.
- **Clean stop.** On burnout the monitor sets the `stop` flag and broadcasts on
  the condition variable, so coders blocked in `pthread_cond_wait` wake up,
  see the flag and leave. All coder loops check the flag, and all threads are
  joined before everything is freed.
- **Log serialization.** All output goes through one mutex (`stop_lock`). The
  stop flag is checked while holding it, so no coder message can appear after
  the `burned out` line, and two messages never interleave on one line.

## Thread synchronization mechanisms

| Primitive | Protects |
|---|---|
| `pthread_mutex_t dongles[i]` (one per dongle) | Physical ownership of dongle `i`, so no two coders hold it at once. |
| `pthread_mutex_t heap->key` + `pthread_cond_t heap->queue` | The priority queue (heap), the per-dongle `cooldown_until` and availability flags, and the sleeping/waking of waiting coders. |
| `pthread_mutex_t stop_lock` | The `stop` flag and all writes to stdout (log serialization). |
| `pthread_mutex_t state_lock` (one per coder) | `last_compile_time` and `compiles_done`, shared between a coder and the monitor. |

### How a coder gets its dongles

1. The coder locks `heap->key`, computes its priority (arrival counter for
   `fifo`, deadline for `edf`) and inserts itself into the heap.
2. While it is not its turn (a dongle is taken or cooling down, or a
   higher-priority neighbour can take its dongles), it waits on `heap->queue`
   (`pthread_cond_wait`), or sleeps until the cooldown ends.
3. When it is its turn, it removes itself from the heap, marks both dongles as
   taken, broadcasts, and releases `heap->key`.
4. It then locks the two dongle mutexes (in address order), prints
   `has taken a dongle` twice and `is compiling`, and sets `last_compile_time`.
5. After compiling it unlocks the dongles, locks `heap->key`, records the
   cooldown end time, marks the dongles as available again and broadcasts so
   waiting coders re-check their condition.

### Examples of race prevention

- **No dongle duplication:** the dongle mutex guarantees exclusive ownership,
  and the availability flags (changed only under `heap->key`) stop the
  scheduler from granting the same dongle to two coders.
- **No lost wake-up on stop:** a coder re-checks `stop` while holding
  `heap->key` before calling `pthread_cond_wait`, and the monitor takes
  `heap->key` before its final broadcast. The monitor can therefore only
  broadcast when the coder is already waiting or has not yet checked the flag.
- **Coder/monitor communication:** the coder updates `last_compile_time` and
  `compiles_done` under its own `state_lock`; the monitor reads them under the
  same lock. The monitor communicates back through `stop`, protected by
  `stop_lock`.
- **Consistent lock order:** the only nested locks are `heap->key` followed by
  `state_lock` or `stop_lock`, and dongle mutexes followed by `stop_lock`.
  Nobody takes them in the opposite order, so these locks cannot deadlock each
  other.