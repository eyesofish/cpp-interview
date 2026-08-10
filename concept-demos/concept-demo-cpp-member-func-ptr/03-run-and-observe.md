# 03 — 运行和观察

## 默认编译

```bash
cd concept-demos/concept-demo-cpp-member-func-ptr/src
clang++ -std=c++20 -Wall -Wextra -Wpedantic bad.cpp -o bad
clang++ -std=c++20 -Wall -Wextra -Wpedantic good.cpp -o good
clang++ -std=c++20 -Wall -Wextra -Wpedantic -pthread invoke_demo.cpp -o invoke-demo
```

三个文件都应成功。

## 故意失败

```bash
clang++ -std=c++20 -DSHOW_DIRECT_CALL_ERROR bad.cpp -o bad
clang++ -std=c++20 -DSHOW_SIGNATURE_ERROR bad.cpp -o bad
```

应看到两类诊断：

- 成员函数指针不能脱离对象直接 `()`。
- `void (RaftNode::*)()` 不能构造 `std::function<void()>`，因为签名缺少对象参数。

诊断措辞因编译器而异，不按固定行号或文本背诵。

## 观察重点

- `std::function<void(RaftNode&)>` 可以直接保存成员函数指针。
- `std::function<void()>` 需要 lambda 等方式捕获对象。
- `std::thread(member, &node)` 把对象作为调用参数传入。
- 三种方式都不自动解决对象生命周期。
