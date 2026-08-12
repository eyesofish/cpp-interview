# cpp-interview Guided Interview Notes

> Default format: English interview question + English model answer. Chinese is used only when clarification is necessary.

## 1. Object Lifetime and Non-Owning Borrows

1. When is the object returned by `makeString()` destroyed?
    - [x] **Prerequisite 1.P1** At `cpp-language/learning-dangling-stringview/demo.cpp:9`, does `makeString()` return a `std::string` object or an address pointing to a string?
    - [ ] **Main Question 1.Q1** At `cpp-language/learning-dangling-stringview/demo.cpp:32`, why does `p` become dangling after the full expression containing `makeString().c_str()` ends?
2. Why can `std::string_view` observe data without owning it?
    - [ ] **Prerequisite 1.P2** At `cpp-language/learning-dangling-stringview/demo.cpp:49`, does `sv` store its own copy of the characters?
    - [ ] **Main Question 1.Q2** At `cpp-language/learning-dangling-stringview/demo.cpp:49`, after the temporary `std::string` is destroyed, what meaning do the pointer and length stored by `sv` still have?
3. Why does a named owner extend the valid lifetime of a borrow?
    - [ ] **Prerequisite 1.P3** At `cpp-language/learning-dangling-stringview/demo.cpp:65`, where does the lifetime of the local variable `owner` end?
    - [ ] **Main Question 1.Q3** At `cpp-language/learning-dangling-stringview/demo.cpp:70`, which two conditions must remain true for `p` and `sv` to stay valid?
4. Why can a borrow become invalid even while its owner is still alive?
    - [ ] **Prerequisite 1.P4** At `interview/guides/answer-quality.md:20`, which external handles become invalid after a `std::vector` reallocates?
    - [ ] **Main Question 1.Q4** Returning to `cpp-language/learning-dangling-stringview/demo.cpp:70`, why would an old `p` become dangling if a later mutation of `owner` triggered reallocation?
5. What is the difference between a const pointer and a pointer to const?
    - [ ] **Prerequisite 1.P5** At `cpp-language/const-pointer/demo.cc:6`, does `const` in `int* const pointer` constrain the address or the pointed-to `int`?
    - [ ] **Main Question 1.Q5** At `cpp-language/const-pointer/demo.cc:6`, why is `*pointer = 30` valid while assigning a different address to `pointer` is invalid?

> Discussion Notes
>
> - Current understanding: `makeString()` returns an owning `std::string` object by value, not a raw pointer or a reference to a local object.
> - Reusable pattern: First distinguish an owning object from a non-owning pointer or view, then reason about lifetime.
> - Trade-off: Returning by value communicates ownership clearly, and modern C++ usually avoids an extra copy through copy elision.
> - Open question: Why borrows created through `c_str()` or `string_view` can dangle when the returned object is temporary.

## 2. RAII, Ownership, and Exception Safety

1. How does a local lock object release a mutex automatically?
    - [ ] **Prerequisite 2.P1** At `cpp-language/scope/demo.cpp:14`, what happens to the local variable `lk` when execution leaves the surrounding braces?
    - [ ] **Main Question 2.Q1** At `cpp-language/scope/demo.cpp:14`, how does `std::unique_lock` bind `mu.lock()` and `mu.unlock()` to object lifetime?
2. What do `shared_ptr` and `weak_ptr` own?
    - [ ] **Prerequisite 2.P2** At `cpp-language/smart-ptr/demo1.cc:5` and `cpp-language/smart-ptr/demo1.cc:6`, which of `sp` and `wp` increases the strong reference count?
    - [ ] **Main Question 2.Q2** At `cpp-language/smart-ptr/demo1.cc:10` and `cpp-language/smart-ptr/demo1.cc:14`, why must code call `wp.lock()` and obtain temporary ownership before dereferencing the object?
3. Why does `mystack` prohibit copying but allow moving?
    - [ ] **Prerequisite 2.P3** At `interview/shousi/mystack.cc:71`, does `data_` represent exclusive ownership or shared ownership?
    - [ ] **Main Question 2.Q3** At `interview/shousi/mystack.cc:19` and `interview/shousi/mystack.cc:21`, what problems are prevented by deleting copy operations and defaulting move operations?
4. How does `grow()` transfer ownership during expansion?
    - [ ] **Prerequisite 2.P4** At `interview/shousi/mystack.cc:60`, for how long do the old and new arrays coexist during expansion?
    - [ ] **Main Question 2.Q4** At `interview/shousi/mystack.cc:60`, if allocation or copying throws, what state can the original `mystack` preserve?
5. Why does the custom exception return its internal string from `what()`?
    - [ ] **Prerequisite 2.P5** At `cpp-language/exception-demo/main.cc:11`, why is the return type of `what()` `const char*`?
    - [ ] **Main Question 2.Q5** At `cpp-language/exception-demo/main.cc:11`, how is the validity of `_msg.c_str()` tied to the exception object's lifetime, and what does `noexcept` promise?

> Discussion Notes
>
> - Current understanding: Not started.
> - Reusable pattern: Not started.
> - Trade-off: Not started.
> - Open questions: All checkboxes in this chapter are pending.

## 3. STL, Generic Interfaces, Polymorphism, and Callbacks

1. Why does advancing a reverse iterator move toward earlier elements?
    - [ ] **Prerequisite 3.P1** At `cpp-language/iterator-practice/main.cc:7`, which logical boundaries do `rbegin()` and `rend()` represent?
    - [ ] **Main Question 3.Q1** At `cpp-language/iterator-practice/main.cc:7`, why does `++iterator` on a reverse iterator visit the previous element in the underlying container?
2. Why does `RingBuffer<T>` accept by value and then move?
    - [ ] **Prerequisite 3.P2** At `concept-demos/concept-demo-ring-buffer/cpp/RingBufferDemo.cpp:18`, is the parameter `T value` an independent object for this call?
    - [ ] **Main Question 3.Q2** At `concept-demos/concept-demo-ring-buffer/cpp/RingBufferDemo.cpp:18` and `concept-demos/concept-demo-ring-buffer/cpp/RingBufferDemo.cpp:29`, how do `std::move` and `std::optional<T>` express ownership transfer and an empty slot?
3. Why can builder calls be chained?
    - [ ] **Prerequisite 3.P3** At `design-patterns/builder/builder.cc:25`, does `setName()` return a copy or a reference to the current builder?
    - [ ] **Main Question 3.Q3** At `design-patterns/builder/builder.cc:41`, after `build()` returns a `Person` by value, does the product still share state with the builder?
4. Why is a virtual destructor required when a factory returns a base-class pointer?
    - [ ] **Prerequisite 3.P4** At `design-patterns/factory/factory_model.cc:32`, which return type hides the concrete shape type?
    - [ ] **Main Question 3.Q4** At `design-patterns/factory/factory_model.cc:10`, when a `Circle` is destroyed through `unique_ptr<Shape>`, which destructor chain is guaranteed by the virtual destructor?
5. Why must a member-function pointer be invoked with an object?
    - [ ] **Prerequisite 3.P5** At `concept-demos/concept-demo-cpp-member-func-ptr/src/invoke_demo.cpp:16`, does `member` contain an object address?
    - [ ] **Main Question 3.Q5** At `concept-demos/concept-demo-cpp-member-func-ptr/src/invoke_demo.cpp:18` and `concept-demos/concept-demo-cpp-member-func-ptr/src/invoke_demo.cpp:20`, how do `std::invoke`, `std::function`, and `std::thread` each supply the target object?

> Discussion Notes
>
> - Current understanding: Not started.
> - Reusable pattern: Not started.
> - Trade-off: Not started.
> - Open questions: All checkboxes in this chapter are pending.

## 4. Thread Lifetime and Synchronization Protocols

1. How long must `this` remain alive when a member function runs in another thread?
    - [ ] **Prerequisite 4.P1** At `concurrency/thread-starter/thread_member_demo.cpp:13`, can `&Worker::Run` execute without a specific `Worker` object?
    - [ ] **Main Question 4.Q1** At `concurrency/thread-starter/thread_member_demo.cpp:11`, if `Start()` used `detach()` and `w` were destroyed early, what lifetime failure could occur?
2. Why is the callback moved into the thread's lambda?
    - [ ] **Prerequisite 4.P2** At `concurrency/multi-thread/callback.cc:7`, which stack frame originally owns the parameter `callback`?
    - [ ] **Main Question 4.Q2** At `concurrency/multi-thread/callback.cc:10`, how does `[callback = std::move(callback)]` keep the callback alive until the worker thread invokes it?
3. Why is a single `if` check insufficient around a condition variable?
    - [ ] **Prerequisite 4.P3** At `concept-demos/concept-demo-cpp-condition-variable/src/bad.cpp:19`, is `queue.empty()` a one-time observation or a permanent fact?
    - [ ] **Main Question 4.Q3** At `concept-demos/concept-demo-cpp-condition-variable/src/bad.cpp:21`, why can a spurious wakeup or another consumer invalidate the queue precondition before this consumer continues?
4. What does the predicate form of `wait()` repeatedly check?
    - [ ] **Prerequisite 4.P4** At `concept-demos/concept-demo-cpp-condition-variable/src/good.cpp:21`, which two conditions allow the consumer to proceed?
    - [ ] **Main Question 4.Q4** At `concept-demos/concept-demo-cpp-condition-variable/src/good.cpp:21`, how does `wait(lock, predicate)` coordinate sleeping, mutex reacquisition, and state rechecking?
5. How do `done` and `notify_all()` form a shutdown protocol?
    - [ ] **Prerequisite 4.P5** At `concept-demos/concept-demo-cpp-condition-variable/src/good.cpp:12`, is `done` an event counter or shared state protected by the mutex?
    - [ ] **Main Question 4.Q5** At `concept-demos/concept-demo-cpp-condition-variable/src/good.cpp:53`, why must shutdown wake every consumer instead of notifying only one?

> Discussion Notes
>
> - Current understanding: Not started.
> - Reusable pattern: Not started.
> - Trade-off: Not started.
> - Open questions: All checkboxes in this chapter are pending.

## 5. Thread Pools, Ring Buffers, and Scheduler Invariants

1. Why must a worker wait for either available work or shutdown?
    - [ ] **Prerequisite 5.P1** At `concurrency/multi-thread/thread_pool.cc:29`, which two shared states are read by the wait predicate?
    - [ ] **Main Question 5.Q1** At `concurrency/multi-thread/thread_pool.cc:32`, why may a worker exit only when both `stop_` is true and `tasks_` is empty?
2. How does `packaged_task` deliver a return value or exception to the caller?
    - [ ] **Prerequisite 5.P2** At `concurrency/multi-thread/thread_pool.cc:52`, does `packaged_task<return_type()>` wrap an invocation or an already computed result?
    - [ ] **Main Question 5.Q2** At `concurrency/multi-thread/thread_pool.cc:47`, after the pool executes the task, how does `future.get()` observe its return value or exception?
3. Does the thread-pool destructor drain or cancel queued work?
    - [ ] **Prerequisite 5.P3** At `concurrency/multi-thread/thread_pool.cc:76`, do existing queued tasks disappear when `stop_` becomes true?
    - [ ] **Main Question 5.Q3** At `concurrency/multi-thread/thread_pool.cc:72`, use the worker exit condition to explain why destruction finishes existing tasks before joining the workers.
4. Why can `head_ == tail_` not distinguish full from empty by itself?
    - [ ] **Prerequisite 5.P4** At `concept-demos/concept-demo-ring-buffer/cpp/BadRingBufferDemo.cpp:25`, what equality can reappear after the indices wrap around?
    - [ ] **Main Question 5.Q4** Compare `concept-demos/concept-demo-ring-buffer/cpp/RingBufferDemo.cpp:50`: how does `size_` remove the full-versus-empty ambiguity, and what synchronization cost does it add?
5. How do slots and remaining rounds avoid scanning every timer?
    - [ ] **Prerequisite 5.P5** At `concept-demos/concept-demo-timing-wheel/main.cpp:64`, does `roundsLeft` store an absolute deadline or the number of remaining wheel rotations?
    - [ ] **Main Question 5.Q5** At `concept-demos/concept-demo-timing-wheel/main.cpp:95` and `concept-demos/concept-demo-timing-wheel/main.cpp:102`, how do `currentSlot_` and `roundsLeft` jointly determine when a timer fires?

> Discussion Notes
>
> - Current understanding: Not started.
> - Reusable pattern: Not started.
> - Trade-off: Not started.
> - Open questions: All checkboxes in this chapter are pending.

## 6. Algorithmic Modeling and Handwritten Correctness

1. What is the binary-search invariant for the first missing value?
    - [ ] **Prerequisite 6.P1** At `interview/shousi/min_missing_non_negative_integer.cc:7`, how do the sorted, strictly increasing, non-negative input constraints relate indices to values?
    - [ ] **Main Question 6.Q1** At `interview/shousi/min_missing_non_negative_integer.cc:15`, why must the answer be to the right when `nums[middle] == middle`?
2. What unresolved dependency does `indegree` represent in topological sorting?
    - [ ] **Prerequisite 6.P2** At `algorithms/leetcode/207.cc:9`, does `indegree[course]` count outgoing edges or edges pointing to that course?
    - [ ] **Main Question 6.Q2** At `algorithms/leetcode/207.cc:37`, why may a course enter the `ready` queue only when its indegree reaches zero?
3. Why does multi-source BFS count time using `layerSize`?
    - [ ] **Prerequisite 6.P3** At `algorithms/leetcode/994.cc:43`, do the nodes already in the queue at the start of the iteration belong to the same minute?
    - [ ] **Main Question 6.Q3** At `algorithms/leetcode/994.cc:68`, how does `fresh == 0 ? minutes : -1` distinguish complete reachability from isolated fresh oranges?
4. Why can Dijkstra's algorithm leave stale distances in the priority queue?
    - [ ] **Prerequisite 6.P4** At `algorithms/learning-dijkstra/05_手搓Demo步骤.md:75`, why can the same node be pushed into the priority queue more than once?
    - [ ] **Main Question 6.Q4** At `algorithms/learning-dijkstra/05_手搓Demo步骤.md:75`, why is `d != dist[u]` sufficient to identify a stale queue entry?
5. What invariant does Quick Select's partition operation maintain?
    - [ ] **Prerequisite 6.P5** At `algorithms/quick-select/README.md:309`, after choosing `nums[r]` as the pivot, why is it kept out of the scan until the end?
    - [ ] **Main Question 6.Q5** At `algorithms/quick-select/README.md:308`, after partition returns, why is only the side containing the target index searched recursively?

> Discussion Notes
>
> - Current understanding: Not started.
> - Reusable pattern: Not started.
> - Trade-off: Not started.
> - Open questions: All checkboxes in this chapter are pending.

## 7. Linux I/O, TCP, and RPC Failure Semantics

1. Why does one `read()` or `write()` call not necessarily complete a message?
    - [ ] **Prerequisite 7.P1** At `interview/notes/linux-network-rpc.md:24`, does a short read or short write mean the system call failed?
    - [ ] **Main Question 7.Q1** At `interview/notes/linux-network-rpc.md:25`, after non-blocking I/O returns `EAGAIN`, which progress must the application preserve before waiting for the next readiness event?
2. Why must edge-triggered epoll usually drain I/O until `EAGAIN`?
    - [ ] **Prerequisite 7.P2** At `interview/notes/linux-network-rpc.md:39`, does epoll report message completion or that an operation may currently make progress?
    - [ ] **Main Question 7.Q2** At `interview/notes/linux-network-rpc.md:44`, if an ET handler reads only once and returns to the event loop, how can unread data become stranded?
3. Why does the active closer usually enter `TIME_WAIT`?
    - [ ] **Prerequisite 7.P3** At `interview/notes/linux-network-rpc.md:67`, can the two directions of a TCP connection close independently?
    - [ ] **Main Question 7.Q3** At `interview/notes/linux-network-rpc.md:67`, what protection does `TIME_WAIT` provide for retransmitting the final ACK and allowing old packets to expire?
4. Why must a length-prefixed protocol enforce a maximum frame length?
    - [ ] **Prerequisite 7.P4** At `interview/notes/linux-network-rpc.md:87`, does a TCP byte stream preserve application message boundaries?
    - [ ] **Main Question 7.Q4** At `interview/notes/linux-network-rpc.md:90`, what resource failure can occur if a parser allocates directly from an attacker-controlled length?
5. Why must retries be designed together with idempotency and deadlines?
    - [ ] **Prerequisite 7.P5** At `interview/notes/linux-network-rpc.md:120`, may an individual retry ignore the remaining end-to-end request budget?
    - [ ] **Main Question 7.Q5** At `interview/notes/linux-network-rpc.md:133`, why does receiving no response after a write timeout fail to prove that the server did not execute the operation?

> Discussion Notes
>
> - Current understanding: Not started.
> - Reusable pattern: Not started.
> - Trade-off: Not started.
> - Open questions: All checkboxes in this chapter are pending.

## 8. MySQL, Redis, and Cache Consistency

1. Why can a secondary-index lookup require a table lookup?
    - [ ] **Prerequisite 8.P1** At `interview/notes/storage-cache-core.md:13`, does an InnoDB secondary-index leaf usually store the full row or the primary-key value?
    - [ ] **Main Question 8.Q1** At `interview/notes/storage-cache-core.md:15`, why can a covering index avoid a second lookup in the clustered index?
2. Why is the composite index `(a, b, c)` more nuanced than the leftmost-prefix rule?
    - [ ] **Prerequisite 8.P2** At `interview/notes/storage-cache-core.md:19`, in which field order are index entries organized?
    - [ ] **Main Question 8.Q2** At `interview/notes/storage-cache-core.md:19`, how do range predicates, ordering, and selected columns jointly determine whether the index is useful?
3. Why do snapshot reads and current reads have different visibility under MVCC?
    - [ ] **Prerequisite 8.P3** At `interview/notes/storage-cache-core.md:29`, which read/write conflicts are version records intended to reduce?
    - [ ] **Main Question 8.Q3** At `interview/notes/storage-cache-core.md:38`, how do isolation level and statement type jointly affect visible versions and locking?
4. What ranges are protected by record, gap, and next-key locks?
    - [ ] **Prerequisite 8.P4** At `interview/notes/storage-cache-core.md:44` through `interview/notes/storage-cache-core.md:46`, are an existing record and the gap between records protected by the same lock concept?
    - [ ] **Main Question 8.Q4** At `interview/notes/storage-cache-core.md:44` through `interview/notes/storage-cache-core.md:46`, why can a next-key lock be understood as the combined range of a record lock and a gap lock?
5. How do `KEYS` and `SCAN` differ in blocking and iteration semantics?
    - [ ] **Prerequisite 8.P5** At `interview/notes/storage-cache-core.md:86`, who is delayed when Redis executes a long-running command on its single command-execution thread?
    - [ ] **Main Question 8.Q5** At `interview/notes/storage-cache-core.md:88`, why may `SCAN` return duplicate elements while still being more controllable than a production-wide `KEYS` scan?
6. Why is there no naturally strongly consistent write order for cache-aside?
    - [ ] **Prerequisite 8.P6** At `interview/notes/storage-cache-core.md:109` and `interview/notes/storage-cache-core.md:110`, are the database update and cache mutation part of one atomic transaction?
    - [ ] **Main Question 8.Q6** At `interview/notes/storage-cache-core.md:114`, how can concurrent access and partial failure produce stale cache data, hot-key breakdown, or cache avalanche?

> Discussion Notes
>
> - Current understanding: Not started.
> - Reusable pattern: Not started.
> - Trade-off: Not started.
> - Open questions: All checkboxes in this chapter are pending.

## 9. Project Deep Dives and System Design

1. Why must a design begin with QPS, latency, and cost constraints?
    - [ ] **Prerequisite 9.P1** At `interview/guides/project-deep-dive.md:8`, can a claim such as "the system is fast" be verified without a scale or baseline?
    - [ ] **Main Question 9.Q1** At `interview/guides/system-design.md:6`, how do peak QPS, read/write ratio, and latency targets influence component choices?
2. Why must a request path mark synchronous and asynchronous boundaries?
    - [ ] **Prerequisite 9.P2** At `interview/guides/project-deep-dive.md:13`, which state-owning components should be identified from request entry to response?
    - [ ] **Main Question 9.Q2** At `interview/guides/project-deep-dive.md:15`, after work becomes asynchronous, where do errors, ownership, and completion signals go when the original call stack disappears?
3. What different problems do request IDs and idempotency keys solve?
    - [ ] **Prerequisite 9.P3** At `interview/guides/system-design.md:22`, does a request ID used for tracing automatically prevent duplicate execution?
    - [ ] **Main Question 9.Q3** At `interview/guides/system-design.md:22`, which business state must an idempotency key bind to so that timeout retries are safe?
4. Why must message-delivery semantics be designed together with backpressure?
    - [ ] **Prerequisite 9.P4** At `interview/guides/system-design.md:56`, what duplicate-processing risk follows directly from at-least-once delivery?
    - [ ] **Main Question 9.Q4** At `interview/guides/system-design.md:59`, when consumers slow down, how can unbounded backlog turn a latency problem into a resource-exhaustion failure?
5. How should C++ buffer ownership and thread pools appear in observability?
    - [ ] **Prerequisite 9.P5** At `interview/guides/system-design.md:72`, why must buffer ownership remain valid across asynchronous callbacks?
    - [ ] **Main Question 9.Q5** At `interview/guides/system-design.md:90`, which capacity bottlenecks can queue length and thread-pool saturation reveal early?

> Discussion Notes
>
> - Current understanding: Not started.
> - Reusable pattern: Not started.
> - Trade-off: Not started.
> - Open questions: All checkboxes in this chapter are pending.

## 10. Testing, Performance Evidence, and Pressure Follow-Ups

1. Why should interview answers label the kind of fact being stated?
    - [ ] **Prerequisite 10.P1** At `interview/guides/answer-quality.md:14`, `interview/guides/answer-quality.md:24`, and `interview/guides/answer-quality.md:33`, do standard guarantees, common implementations, and ABI details rely on the same evidence?
    - [ ] **Main Question 10.Q1** At `interview/guides/answer-quality.md:43`, why is an empirical claim not universal unless its workload, hardware, and measurement method are stated?
2. Why can signed overflow not be understood by observing one output?
    - [ ] **Prerequisite 10.P2** At `concept-demos/concept-demo-cpp-int-overflow-trap/main.cpp:12`, why does `checkedAdd()` convert both `int` operands to `int64_t` before adding?
    - [ ] **Main Question 10.Q2** At `concept-demos/concept-demo-cpp-int-overflow-trap/main.cpp:49`, why can one output from `triggerUndefinedBehavior()` not establish a language rule for overflow?
3. What can ASan, UBSan, and TSan not prove?
    - [ ] **Prerequisite 10.P3** At `interview/notes/concurrency-memory-model.md:141` and `interview/notes/concurrency-memory-model.md:142`, do TSan and ASan detect the same category of defect?
    - [ ] **Main Question 10.Q3** At `interview/notes/concurrency-memory-model.md:141`, why does a clean run fail to prove that every possible thread interleaving is correct?
4. Why must a performance optimization begin with a comparable baseline?
    - [ ] **Prerequisite 10.P4** At `concept-demos/concept-demo-timing-wheel/main.cpp:165` and `concept-demos/concept-demo-timing-wheel/main.cpp:166`, does `inspections` measure CPU time directly or act as a proxy for algorithmic work?
    - [ ] **Main Question 10.Q4** At `concept-demos/concept-demo-timing-wheel/main.cpp:164`, can this assertion prove that the timing wheel is faster for every workload, and which benchmark conditions are still missing?
5. How should you reason through a "10x traffic" follow-up?
    - [ ] **Prerequisite 10.P5** At `interview/guides/project-deep-dive.md:68`, can 10x growth affect single-node throughput, state size, or both?
    - [ ] **Main Question 10.Q5** At `interview/guides/project-deep-dive.md:70`, how do you continue from the first bottleneck into sharding, synchronization, backpressure, cost, and recovery?
6. Why must a project achievement be tied to verifiable evidence?
    - [ ] **Prerequisite 10.P6** At `interview/guides/project-deep-dive.md:27`, which parts of symptom, investigation, root cause, and fix are needed to describe the hardest problem credibly?
    - [ ] **Main Question 10.Q6** At `interview/guides/project-deep-dive.md:39`, if no pre-optimization baseline was recorded, how should you answer honestly and propose a validation plan?

> Discussion Notes
>
> - Current understanding: Not started.
> - Reusable pattern: Not started.
> - Trade-off: Not started.
> - Open questions: All checkboxes in this chapter are pending.
