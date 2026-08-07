# C++ Interview Prep / C++ 面试准备库

> C++ 后端开发面试准备仓库：八股笔记、手写代码练习、概念深度演示、面经复盘。
> Private repo — C++ backend interview prep: concept notes, handwriting drills, concept demos, and debriefs.

## 🎯 定位

本仓库围绕 **C++ 语言底层、并发编程、算法、设计模式** 四大核心面试主题组织，另包含公司面经和系统方向八股笔记。

## 🗂 目录结构

```
cpp-interview/
├── algorithms/              # 算法题解
│   ├── leetcode/            #   LeetCode 题解 (207, 994)
│   ├── acm/                 #   ACM 算法竞赛练习
│   ├── learning-dijkstra/   #   Dijkstra 深入学习笔记
│   └── quick-select/        #   快速选择算法教程
├── concept-demos/           # 概念深度演示 (每个单元含 01-05 渐进教程 + src/)
│   ├── concept-demo-ring-buffer/          #   环形缓冲区 (含 C++/Java 双版本)
│   ├── concept-demo-cpp-condition-variable/  # 条件变量
│   ├── concept-demo-cpp-member-func-ptr/     # 成员函数指针
│   ├── concept-demo-cpp-int-overflow-trap/   # 整数溢出陷阱
│   └── concept-demo-timing-wheel/         #   时间轮
├── concurrency/             # 并发专题
│   ├── circular-array/third-party-examples/  # 三方队列实现参考 (Boost, Folly, SPSCQueue)
│   ├── multi-thread/        #   多线程基础
│   └── thread-starter/      #   std::thread 入门教程
├── cpp-language/            # C++ 语言特性实验
│   ├── before-main/ const-pointer/ derived/ double-test/ exception-demo/
│   ├── fp/ function-demo/ iterator-practice/ multi-inherit/ pointer/
│   ├── learning-dangling-stringview/  # dangling 引用/string_view 深度学习
│   ├── scope/ smart-ptr/              # 作用域 / 智能指针 (含 placement-new)
│   └── (其他)
├── design-patterns/         # 设计模式 (C++ 版)
│   ├── adapter/ builder/ factory/
├── interview/               # 面试笔记 & 面经
│   ├── notes/               #   八股笔记: C++.md (完整版), cpp_8_parts.md (精简版), DB, 文件系统
│   ├── shousi/              #   手写代码练习
│   └── 面经/                #   公司面试复盘 (米哈游/阿里/字节/腾讯/美团/微软/HPE)
├── scratch/                 # 临时实验代码
└── inbox/                   # 本地草稿 (gitignored)
```

## 📇 索引

<!-- INDEX_START -->
| 主题 | 路径 | 说明 |
|------|------|------|
| C++ 八股 (完整) | `interview/notes/C++.md` | 231KB 完整八股笔记 |
| C++ 八股 (精简) | `interview/notes/cpp_8_parts.md` | 八大模块精简版 |
| C++ 底层速补 | `interview/notes/05_C++底层高频速补.md` | C++ 底层高频考点 |
| C++ 底层自测 | `interview/notes/10_C++底层高频自测题.md` | C++ 底层自测题 |
| 数据库八股 | `interview/notes/database_8_parts.md` | 数据库面试笔记 |
| 文件系统八股 | `interview/notes/filesystem_analysis.md` | 文件系统分析笔记 |
| 环形缓冲区 | `concept-demos/concept-demo-ring-buffer/` | concept-demo 教程 |
| 条件变量 | `concept-demos/concept-demo-cpp-condition-variable/` | concept-demo 教程 |
| 成员函数指针 | `concept-demos/concept-demo-cpp-member-func-ptr/` | concept-demo 教程 |
| 整数溢出陷阱 | `concept-demos/concept-demo-cpp-int-overflow-trap/` | concept-demo 教程 |
| 时间轮 | `concept-demos/concept-demo-timing-wheel/` | concept-demo 教程 |
| Dangling 引用 | `cpp-language/learning-dangling-stringview/` | string_view/dangling 深度学习 |
| Dijkstra 算法 | `algorithms/learning-dijkstra/` | 算法深入学习笔记 |
| QuickSelect | `algorithms/quick-select/` | 快速选择算法教程 |
| 并发队列参考 | `concurrency/circular-array/third-party-examples/` | Boost/Folly/SPSCQueue 源码参考 |
| 面经 | `interview/面经/` | 17 篇公司面试复盘 |
<!-- INDEX_END -->

## ➕ 如何新增

### 添加 concept-demo 单元
1. 在 `concept-demos/` 下创建 `concept-demo-<topic>/` 目录
2. 按 01-05 编号创建 .md 教程文件 + `src/` 放代码
3. 添加到上方的 INDEX 表格（`<!-- INDEX_START/END -->` 之间）

### 添加面经
1. 在 `interview/面经/` 下创建 `<公司名>_<岗位>.md`
2. 文件名可用中文

### 添加算法
1. LeetCode: `algorithms/leetcode/<题号>.cc`
2. 竞赛题: `algorithms/acm/<题目>.cc`

## ⚠️ 注意

- **不提交构建产物**: .exe / .o / .class 已被 .gitignore 排除
- **概念演示单元规范**: 每个 concept-demo 目录必须包含 01-05 .md + README.md + src/
- **目录命名**: kebab-case（如 `smart-ptr`），文件可用中文名
- **第三方代码**: `concurrency/circular-array/third-party-examples/` 中的代码仅供参考阅读，不要修改
- **隐私**: 本仓库为私有仓库，面经含个人面试记录，不要公开
