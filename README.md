# 二进制堆（二项堆）及其应用 —— 数据结构课程设计

本项目按课程设计要求完成：设计基于 STL 框架的二进制堆（二项堆）抽象数据类型并给出 C++17 实现，再应用其基本运算实现一个简单的任务调度程序。三人分工完成，代码只用到大一学过的 C++17 基础语法（类模板、`std::vector`、`std::string`、拷贝与移动），没有使用任何第三方库。

## 一、问题分析

二进制堆是在二项树 `Bk` 上建立的数据结构：

- `B0` 只有一个结点；`Bk` 由两棵 `B(k-1)` 链接而成（一棵的根作另一棵根的孩子），所以 `Bk` 共有 `2^k` 个结点。
- 一组关键字用若干棵二项树组成的**森林**表示，森林中任意两棵树的度数互不相同，且每棵树都满足最小堆序（父亲不大于孩子）。

这样，元素个数 `n` 写成二进制后，每一位上的 1 就对应森林里的一棵二项树。例如 `n = 10 = 1010B`，森林里就正好是 `B3` 和 `B1` 两棵树。插入元素就像二进制加法一样“进位”，删除最小元素就像“退位”：把最小根摘掉，它的孩子重新放回森林。合并两个堆也只是把两个森林按度数逐位链接，这正是二进制堆适合做优先队列的原因。

## 二、ADT 定义

```
ADT BinomialHeap( T, Compare )

数据对象:
    D = { a1, a2, ..., an }，每个元素属于类型 T，元素之间按比较器 Compare 定序

数据关系:
    由若干棵二项树 B0, B1, B2, ... 组成的森林，
    度数互不相同，每棵树满足堆序：parent.key <= child.key

基本操作:
    empty()             : bool            若堆为空返回 true
    size()              : size_t          返回元素个数
    top()               : const T&        取堆顶（最小）元素，堆空时抛 out_of_range
    push(value)         : void            插入元素 value
    pop()               : T               删除并返回最小元素，堆空时抛 out_of_range
    merge(other)        : void            把堆 other 合并进本堆，other 变为空堆
    clear()             : void            清空堆
    swap(other)         : void            交换两个堆
    print(os)           : void            打印森林结构（调试用）
    validate()          : bool            检查堆性质是否成立（测试用）

    构造与销毁: BinomialHeap() / 拷贝构造 / 移动构造 / 赋值 / ~BinomialHeap()
```

## 三、文件结构

```
二进制堆课程设计/
├── include/
│   ├── BinomialHeap.h          // 二进制堆 ADT（模板类 + 嵌套结点结构体）
│   ├── PriorityQueue.h         // 适配层：用二进制堆实现的优先队列
│   └── TaskScheduler.h         // 应用层：Task / TaskCompare / TaskScheduler
├── src/
│   └── main.cpp                // 交互菜单 + 四个演示
├── tests/
│   └── test_binomial_heap.cpp  // HeapTester 单元测试
├── diagrams/
│   ├── 总体类图.png / .svg / .dot
│   ├── 功能类图.png / .svg / .dot
│   └── 三人分工类图.png / .svg / .dot
├── CMakeLists.txt
└── README.md
```

## 四、类的设计说明

### 4.1 `BinomialHeap<T, Compare>`（文件 `include/BinomialHeap.h`）

二进制堆的 ADT，`T` 是关键字类型，`Compare` 是比较器，默认 `std::less<T>`（最小元素在堆顶）。类的内部只有三个数据成员：

- `m_trees`：`std::vector<Node*>`，`m_trees[d]` 指向度数为 `d` 的二项树根结点，没有这棵树就是 `nullptr`。数组下标就是度数，所以和二进制位直接对应。
- `m_size`：元素个数。
- `m_cmp`：比较器对象。

主要成员函数：

- `linkTrees(a, b)`：两棵度数相同的树链接成一棵，关键字小的根作新根，返回新根。
- `addTree(tree)`：把一棵树放进森林，若该度数已有树就链接后继续“进位”，直到空位为止。
- `findMinRoot()`：扫描森林中的根，返回最小者。
- `push()` = `addTree(new Node(value))`；`pop()` = 找到最小根 → 摘下这棵树 → 把它的孩子逐一 `addTree` 放回 → 删除根结点。
- `merge(other)`：把 `other` 森林中每棵树都 `addTree` 到本堆里。
- `cloneTree()`、`destroyTree()`：配合拷贝构造和析构，保证深拷贝、不泄漏内存；`operator=` 用“拷贝并交换”写法，同时支持拷贝赋值和移动赋值。
- `print()`、`printTree()`、`validate()`、`checkTree()`：打印森林与检验堆性质的辅助函数。

### 4.2 `BinomialHeap::Node`（嵌套结构体）

二项树的结点：`key` 关键字、`degree` 度数、`parent` 父指针、`children` 孩子指针表（`std::vector<Node*>`，孩子度数依次为 `0, 1, ..., degree-1`）。

### 4.3 `PriorityQueue<T, Compare>`（文件 `include/PriorityQueue.h`）

适配层，接口仿照 STL 的 `priority_queue`（`push / top / pop / empty / size`），另外多了 `merge()`（合并两个优先队列）和 `print()`。类里只有一个成员 `m_heap`，所有操作都转调二进制堆的对应运算。由于 `BinomialHeap` 的 `pop()` 返回被删元素，适配器里 `pop()` 写成 `void`，和 STL 习惯保持一致。

### 4.4 应用层 `Task`、`TaskCompare`、`TaskScheduler`（文件 `include/TaskScheduler.h`）

- `Task`：任务实体，字段有编号、名称、优先级、到达时刻、执行用时。
- `TaskCompare`：任务比较器。二进制堆把比较器认为“最小”的元素放在堆顶，所以让越优先的任务在比较器看来越小：优先级数字大的优先，优先级相同则到达早的优先，再相同则编号小的优先。
- `TaskScheduler`：任务调度器，用 `PriorityQueue<Task, TaskCompare>` 作等待队列，提供 `addTask() / addTasks() / mergeFrom() / peek() / runNext() / runAll()` 等操作，可以按优先级依次“执行”任务并输出调度过程。

### 4.5 测试与主程序

- `HeapTester`（`tests/test_binomial_heap.cpp`）：测试类，`runAll()` 依次执行 5 组关键功能测试，`check()` 记录并判断每一处检查。
- `main.cpp`：`interactive()` 提供交互菜单，`demoBasic()`、`demoMerge()`、`demoGeneric()`、`demoApplication()` 是四个演示函数。

## 五、类图

### 5.1 总体类图

![总体类图](diagrams/总体类图.png)

图中实心菱形表示组合关系（整体拥有部分），虚线箭头表示依赖关系：`TaskScheduler` 组合 `PriorityQueue<Task, TaskCompare>`，`PriorityQueue` 组合 `BinomialHeap<T, Compare>`，`BinomialHeap` 组合若干个 `Node`；`HeapTester` 依赖三个类做测试。

### 5.2 功能类图

![功能类图](diagrams/功能类图.png)

按功能分成四层：应用层（任务调度）→ 适配层（优先队列）→ 抽象数据类型层（二进制堆及结点）→ 测试与驱动层，每层列出类的主要功能。

### 5.3 三人分工类图（按功能划分）

![三人分工类图](diagrams/三人分工类图.png)

分工按**功能**划分，不按代码分层：蓝色是成员 A（建堆与插入功能），橙色是成员 B（查询、删除、合并与优先队列功能），灰色是成员 C（调度应用、辅助函数、测试与文档）。`BinomialHeap` 的功能被拆到三个框里显示：成员A负责存储结构、拷贝控制和插入（`push / addTree / linkTrees`），成员B负责 `top / pop / merge`，成员C负责辅助函数（`print / printTree / validate / checkTree`）。虚线箭头表示跨成员的功能协作：B 的 `pop / merge` 调用 A 的 `addTree / linkTrees`，B 的主程序调用 C 的 `TaskScheduler`，C 的 `HeapTester` 测试堆的各项功能。

## 六、三人分工（按功能）

| 成员 | 负责的功能 | 涉及的类和函数 | 交付物 |
| --- | --- | --- | --- |
| 成员A（组长） | 建堆与插入功能：森林存储结构、构造与拷贝控制、插入 | `BinomialHeap`：`m_trees / m_size / m_cmp`、构造/析构/拷贝/移动/赋值、`empty / size`、`push / addTree / linkTrees`、`clear / swap / cloneTree / destroyTree`；`BinomialHeap::Node` | `include/BinomialHeap.h`（存储与插入部分）、`CMakeLists.txt`、整体整合 |
| 成员B | 查询、删除、合并与优先队列功能：取堆顶、删最小、堆合并，并用它实现优先队列和演示程序 | `BinomialHeap`：`top / findMinRoot / pop / merge`；`PriorityQueue` 全部；`main.cpp` 的 `interactive / demoBasic / demoMerge / demoGeneric / demoApplication` | `include/BinomialHeap.h`（`top / pop / merge` 部分）、`include/PriorityQueue.h`、`src/main.cpp` |
| 成员C | 调度应用、辅助与测试功能：任务调度应用、打印与校验辅助函数、单元测试、类图与文档 | `Task / TaskCompare / TaskScheduler`；`BinomialHeap`：`print / printTree / validate / checkTree`；`HeapTester`；`diagrams/`、`README.md` | `include/TaskScheduler.h`、`include/BinomialHeap.h`（辅助函数部分）、`tests/test_binomial_heap.cpp`、`diagrams/`、`README.md` |

## 七、核心算法说明

- **链接 `linkTrees(a, b)`**：`a`、`b` 度数相同，关键字小的作根，另一个作为它的最后一个孩子（`children.push_back`），度数加一。
- **插入 `addTree(tree)`**：从当前度数 `d` 开始，若 `m_trees[d]` 为空就放进去；否则和它是同一度数的树链接，变成 `d+1` 度继续尝试——和二进制加法“满二进一”完全一样。因此插入最多进位 `O(log n)` 次。
- **取最小 `pop()`**：扫一遍森林的根找到最小根（最多 `O(log n)` 个根）；把它摘掉后，它的孩子度数依次是 `0, 1, ..., d-1`，正好可以逐棵放回森林，相当于二进制减法借位；最后删除根结点。
- **合并 `merge(other)`**：把 `other` 的每棵树对本体 `addTree`，等价于二进制加法，时间 `O(log n)`。
- **取堆顶 `top()`**：直接扫森林的根找最小，`O(log n)`。这是本项目为了保证代码简单做的取舍；如果再加一个 `m_min` 指针指向最小根，可以把 `top()` 做到 `O(1)`，这是后续可以改进的地方。

各操作的时间复杂度（`n` 为元素个数）：

| 操作 | 时间复杂度 |
| --- | --- |
| `push` | 最坏 O(log n)，均摊 O(1) |
| `top` | O(log n) |
| `pop` | O(log n) |
| `merge` | O(log n) |
| `empty` / `size` | O(1) |
| `clear` | O(n) |

## 八、应用：基于优先队列的任务调度

`TaskScheduler` 把等待执行的任务放进 `PriorityQueue<Task, TaskCompare>`：

1. 上午、下午两批任务分别加入两个调度器 `morning`、`afternoon`；
2. 用 `morning.mergeFrom(afternoon)` 合并等待队列（底层就是一次 `BinomialHeap::merge`）；
3. `runAll()` 每次取出优先级最高的任务执行，并打印起止时间和总用时。

运行结果示例：

```
当前优先级最高的任务: [5] 修复程序中的 bug

开始按优先级调度:
  第 0 ~ 30 分钟: 执行任务 [5] 修复程序中的 bug（优先级 5，到达时刻 10）
  第 30 ~ 75 分钟: 执行任务 [2] 完成数据结构实验报告（优先级 4，到达时刻 0）
  第 75 ~ 85 分钟: 执行任务 [3] 回复老师的邮件（优先级 3，到达时刻 2）
  第 85 ~ 100 分钟: 执行任务 [7] 准备下午的小组讨论（优先级 3，到达时刻 12）
  第 100 ~ 105 分钟: 执行任务 [1] 打开电脑并检查编译环境（优先级 2，到达时刻 0）
  第 105 ~ 125 分钟: 执行任务 [4] 整理今天的课堂笔记（优先级 2，到达时刻 5）
  第 125 ~ 133 分钟: 执行任务 [6] 备份课程设计源代码（优先级 1，到达时刻 0）
  全部完成，共执行 7 个任务，总用时 133 分钟。
```

## 九、编译与运行

需要支持 C++17 的编译器（g++ 8 以上、Dev-C++ 5.11 以上开启 `-std=c++17`、VS2017 以上）。

命令行（在项目根目录下执行）：

```bash
# 编译主程序
g++ -std=c++17 -O2 -Iinclude src/main.cpp -o binheap

# 编译并运行单元测试
g++ -std=c++17 -O2 -Iinclude tests/test_binomial_heap.cpp -o test_binomial_heap
./test_binomial_heap
```

Windows 下把生成的文件名加上 `.exe` 即可。也可以用 CMake：

```bash
cmake -S . -B build
cmake --build build
```

运行方式：

- 直接运行 `binheap`：进入交互菜单（插入、取出最小元素、查看堆顶、打印森林、合并另一个堆、清空、任务调度演示、全部演示）。
- 运行 `binheap demo`：不进入菜单，依次执行演示一至演示四。

如果使用 Dev-C++：新建“空项目”，把 `include` 下三个头文件和 `src/main.cpp` 加入项目，在“项目属性 → 编译选项”里加上 `-std=c++17`，包含目录填 `include` 的路径即可。

## 十、测试

`tests/test_binomial_heap.cpp` 里的 `HeapTester` 只保留 5 组关键功能测试，关键操作后用 `validate()` 检查堆性质（森林中每个下标 `d` 上的树的度数等于 `d`、根没有父亲、孩子度数依次为 `0,1,...`、父亲不大于孩子、结点总数等于 `m_size`）。测试用例表如下：

| 编号 | 测试函数 | 测试目的 | 输入 / 操作 | 预期结果 | 结果 |
| --- | --- | --- | --- | --- | --- |
| 1 | `testAddTree()` | 插入：`addTree` 逐位进位、`linkTrees` 链接 | 依次插入 `41 17 25 8 33 19 52 4 12 7`，并打印森林结构 | 每次插入后 `validate()` 为真、`size()` 递增；`top() == 4`；10 = 1010B，森林中正好有 `B1` 和 `B3` 两棵树 | 通过 |
| 2 | `testPop()` | 取堆顶 `top` 与删除最小 `pop` | 插入 `7 3 9 1 5`，查看堆顶并弹出两次，再弹空；最后对空堆调用 `top()`、`pop()` | `top() == 1`；依次弹出 `1`、`3`（每次 `validate()` 为真），之后 `top() == 5`，弹空后 `empty()`；空堆抛 `std::out_of_range` | 通过 |
| 3 | `testMerge()` | 合并 `merge` | a = `{4,1,6}`，b = `{3,5,2}`，`a.merge(b)`；再测自合并 | b 变空、a 有 6 个元素且 `validate()` 为真；a 依次弹出 `1 2 3 4 5 6`；`a.merge(a)` 后元素不变（仍为 9） | 通过 |
| 4 | `testPriorityQueue()` | 优先队列 `PriorityQueue` | 默认 `PriorityQueue<int>` 插入 `5 1 9 3 7` 后弹一次；`PriorityQueue<int, std::greater<int>>` 插入 `5 1 9`，再合并含 `3 7` 的另一个队列 | 默认队列 `size() == 5`、`top() == 1`，弹一次后 `top() == 3`；最大优先队列依次弹出 `9 7 5 3 1`，被合并的队列变空 | 通过 |
| 5 | `testTaskScheduler()` | 任务调度器 `TaskScheduler` | 加入任务 `{1,"完成实验报告",3,0,30}`、`{2,"修复程序 bug",5,5,20}`、`{3,"回复老师邮件",3,1,10}`；另建两个调度器 a（优先级 4）与 b（优先级 4，编号更小）并 `a.mergeFrom(b)` | `waiting() == 3`、`peek().id == 2`；`runNext()` 依次为 2、1、3，时间 20 → 60，`finished() == 3`、队列空；合并后 `b.empty()`、`a.waiting() == 2`、`a.peek().id == 11`（同优先级同到达时刻编号小的优先） | 通过 |

测试输出：

```
========== 二进制堆（二项堆）单元测试 ==========
[通过] 1. 插入 push → addTree / linkTrees（像二进制加法一样进位）
[通过] 2. 取堆顶 top / 删除最小 pop
[通过] 3. 合并 merge
[通过] 4. 优先队列 PriorityQueue
[通过] 5. 任务调度器 TaskScheduler
全部测试通过，共执行 52 处检查。
```

在 Linux 下用 `-fsanitize=address,undefined` 编译运行测试，没有内存泄漏，也没有越界等问题。

## 十一、主要演示输出（`binheap demo` 节选）

```
插入 19 后: 堆顶 = 8, 元素个数 = 6
此时森林结构:
B1: 19(33)
B2: 8(25, 17(41))
说明: 元素个数 6 的二进制是 110, 所以森林里正好是 B2 和 B1 两棵树。
...
全部插入后的森林结构:
B1: 7(12)
B3: 4(52, 19(33), 8(25, 17(41)))
说明: 元素个数 10 的二进制是 1010, 对应 B3 和 B1 两棵树。
```

括号表示法：`3(8, 5(9))` 表示根为 3，两个孩子分别是 8 和 `5(9)`。

## 十二、可以继续改进的地方

1. 给 `BinomialHeap` 增加 `m_min` 指针，把 `top()` 从 `O(log n)` 降到 `O(1)`。
2. 增加 `decreaseKey` / `erase` 运算（需要用结点指针定位，课程设计只要求基本运算，所以没有做）。
3. `TaskScheduler` 目前按任务用时直接累加计算时刻，可以再加入“任务未到时先到达再入队”的模拟。