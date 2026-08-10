# Agent Rules for cpp-interview

本文件为 Claude Code 等 AI 工具在此仓库中工作的规范准则。

## 仓库用途

C++ 后端开发面试准备：八股笔记、手写代码练习、概念深度演示、面经复盘。

## 目录和文件命名

- 目录: **kebab-case**（如 `smart-ptr`、`concept-demos`）
- 内容文件: 可用中文名（如 `自我介绍.md`、`面经/`）
- 根文档: **UPPER-CASE**（README.md, AGENTS.md, CLAUDE.md, .gitignore）
- 概念演示单元: `concept-demo-<topic>/` 格式，含 01-05 编号 .md，并提供清晰命名的代码目录（如 `src/`、`cpp/`）或根入口文件

## 不可提交的内容

- **构建产物**: `*.exe` `*.o` `*.obj` `*.class` `*.out` `*.dat`（已在 .gitignore 中排除）
- `inbox/` 目录下的本地草稿
- IDE/编辑器文件: `.idea/` `.vscode/` `.DS_Store` `Thumbs.db` `*.tmp` `*.swp`

## 添加内容的规范

1. 新增 concept-demo → `concept-demos/concept-demo-<topic>/`，然后 **必须更新根 README 和 `concept-demos/README.md`**
2. 新增面经 → `interview/面经/<公司名>_<岗位>.md`
3. 新增算法 → `algorithms/leetcode/<题号>.cc` 或 `algorithms/acm/<题名>.cc`
4. 新增 C++ 语言特性实验 → `cpp-language/<专题>/`
5. 新增一级专题目录 → 必须提供本目录 README，说明入口、材料等级和验证方式

## 内容可信度

- Canonical 材料必须区分“标准保证”“常见实现”“平台/ABI 相关”和“经验结论”
- 不把未定义行为的某次输出写成确定结果
- 故意不能编译的示例必须由显式编译宏触发，默认验证流程应能通过
- 新增或修改的一方 C/C++ 示例应加入 `scripts/verified-sources.txt`，或在目录 README 中说明为什么不进入可信清单
- 原始面经只记录当时问答，不自动视为标准答案；纠错应以“复盘纠偏”形式保留历史语境

## 第三方参考代码

`concurrency/circular-array/third-party-examples/` 中的代码为 vendored snapshot：
- 来源和 commit SHA 记录在该目录的 README.md 中
- **不要修改**这些参考代码
- 更新方式: 删除旧代码，从 GitHub 重新 clone 指定 commit，更新 README 中的 SHA

## 隐私

本仓库为 **私有仓库**。面经和笔记含个人信息（如面试时间、公司、面试官），不应公开或分享。

## 提交规范

- 提交消息风格: 祈使句 (imperative style)
- 示例: `Add concept-demo for memory barriers` / `Update Tencent Cloud debrief`
- 不做未经许可的大范围重命名或格式修正
