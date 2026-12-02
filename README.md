# Data Structure

这是一个使用 C 语言整理的数据结构与算法学习仓库，主要收录课程练习、算法实现和题目代码。文件会随着学习进度持续更新。

## 主要内容

| 分类 | 涉及内容 | 代表文件 |
| --- | --- | --- |
| 排序与贪心 | 冒泡排序、快速排序、活动选择 | `maopao.c`、`quick_sort.c`、`greedy.c` |
| 字符串算法 | KMP、最长公共子序列、字符串压缩 | `kmp.c`、`lcs.c`、`lsc_matrix.c`、`261014zip_strlen.c` |
| 二叉树 | 遍历、层序建树、宽度计算、右视图、同值路径 | `tree.c`、`2610281.c`、`261028right_inspection_tree.c`、`261028special_route.c` |
| 平衡树 | AVL 树判断与删除 | `261118AVL_judging.c`、`AVL_delete.c` |
| 多路搜索树 | B 树建立、修改以及 B+ 树插入 | `261125Btree_erection.c`、`261125Btree_revision.c`、`261125B+tree.c` |
| 堆与优先队列 | 大根堆、小根堆、双堆维护中位数 | `261111dance_party.c`、`261111shell_recording.c`、`261111stone_moving.c` |
| 二分查找 | 最小可行值、最近值匹配 | `261118ship_conveyance.c`、`261118light_adjusting.c` |
| 并查集与图 | 路径压缩、按高度合并、连通关系 | `union-find.c`、`261202magical_contract.c`、`261202purchase_exhibits.c`、`261202coral_garden` |
| 动态规划与其他练习 | 背包、调度、大整数运算等 | `261021dp_computer.c`、`261014mutiply.c` 等 |

## 文件说明

- 以日期开头的文件使用 `YYMMDD` 格式，例如 `261202` 表示 2026 年 12 月 2 日完成或整理的练习。
- 大多数题目程序从标准输入读取数据，并将结果输出到标准输出。
- `tree.c`、`union-find.c` 和 `AVL_delete.c` 更偏向数据结构接口或课堂代码片段，不一定包含可直接运行的 `main` 函数。
- `261202coral_garden` 是 C 源文件，但保留了原本没有 `.c` 后缀的文件名。

## 编译与运行

需要安装支持 C17 的 GCC 编译器。对于普通 `.c` 文件，可以使用：

```bash
gcc -std=c17 -O2 example.c -o example
```

在 Windows PowerShell 中运行：

```powershell
.\example.exe
```

没有 `.c` 后缀的 `261202coral_garden` 需要显式指定语言：

```bash
gcc -x c -std=c17 -O2 261202coral_garden -o coral_garden
```

不同题目的输入格式并不相同，运行前请先查看对应源文件中的输入处理逻辑。

## 学习主题

这个仓库目前覆盖以下知识点：

- 排序、贪心、动态规划与字符串匹配
- 栈、队列、堆和优先队列
- 二叉树、AVL 树、B 树与 B+ 树
- 二分查找、并查集与基础图连通性问题
- 路径压缩、按高度合并等常见优化方法

## 说明

仓库用于记录个人学习过程。部分文件保留了练习时的命名和实现方式，后续会继续补充注释、测试和更完整的算法实现。
