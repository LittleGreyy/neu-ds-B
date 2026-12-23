// ============================================================
// 文件: test_binomial_heap.cpp
// 内容: 二进制堆（二项堆）关键功能的单元测试（精简版）
//       只保留：插入(addTree/linkTrees)、取堆顶与删除(pop)、合并(merge)、
//       优先队列(PriorityQueue)、任务调度器(TaskScheduler)
// 编译: g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_binomial_heap.cpp -o test_binomial_heap
// ============================================================
#include <cstdlib>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "BinomialHeap.h"
#include "PriorityQueue.h"
#include "TaskScheduler.h"

// 检查条件，不成立就打印信息并结束程序
#define CHECK(cond) check((cond), #cond, __LINE__)

// ------------------------------------------------------------
// HeapTester: 测试类，每个 testXxx 函数对应一个关键功能
// ------------------------------------------------------------
class HeapTester {
public:
    void runAll() {
        testAddTree();
        std::cout << "[通过] 1. 插入 push → addTree / linkTrees（像二进制加法一样进位）" << std::endl;

        testPop();
        std::cout << "[通过] 2. 取堆顶 top / 删除最小 pop" << std::endl;

        testMerge();
        std::cout << "[通过] 3. 合并 merge" << std::endl;

        testPriorityQueue();
        std::cout << "[通过] 4. 优先队列 PriorityQueue" << std::endl;

        testTaskScheduler();
        std::cout << "[通过] 5. 任务调度器 TaskScheduler" << std::endl;

        std::cout << "全部测试通过，共执行 " << m_checks << " 处检查。" << std::endl;
    }

private:
    void check(bool ok, const char* expression, int line) {
        ++m_checks;
        if (!ok) {
            std::cerr << "检查失败: " << expression << "  (第 " << line << " 行)" << std::endl;
            std::exit(1);
        }
    }

    // 1. 插入：push 新建 B0 后由 addTree 逐位进位、linkTrees 链接两棵同度数树
    void testAddTree() {
        BinomialHeap<int> h;
        int a[] = {41, 17, 25, 8, 33, 19, 52, 4, 12, 7};
        for (int i = 0; i < 10; ++i) {
            h.push(a[i]);
            CHECK(h.validate());            // 每次进位后度数互不相同、满足堆序
            CHECK(h.size() == static_cast<std::size_t>(i + 1));
        }
        CHECK(h.top() == 4);

        // 10 = 1010B，森林里应正好是 B3 和 B1 两棵树
        std::ostringstream os;
        h.print(os);
        std::string s = os.str();
        CHECK(s.find("B1:") != std::string::npos && s.find("B3:") != std::string::npos);
    }

    // 2. 取堆顶 / 删除最小：最小值一定在某个根上；摘掉最小根后它的孩子重新 addTree 放回
    void testPop() {
        BinomialHeap<int> h;
        for (int x : {7, 3, 9, 1, 5}) h.push(x);
        CHECK(h.top() == 1);
        CHECK(h.pop() == 1 && h.validate());
        CHECK(h.pop() == 3 && h.validate());
        CHECK(h.top() == 5);
        while (!h.empty()) h.pop();
        CHECK(h.empty());

        bool thrown = false;  // 空堆 top / pop 都应该抛出 out_of_range
        try { h.top(); } catch (const std::out_of_range&) { thrown = true; }
        CHECK(thrown);
        thrown = false;
        try { h.pop(); } catch (const std::out_of_range&) { thrown = true; }
        CHECK(thrown);
    }

    // 3. 合并：把 other 的每棵树逐度数 addTree 进本堆
    void testMerge() {
        BinomialHeap<int> a, b;
        for (int x : {4, 1, 6}) a.push(x);
        for (int x : {3, 5, 2}) b.push(x);
        a.merge(b);
        CHECK(b.empty() && a.size() == 6 && a.validate());
        for (int want : {1, 2, 3, 4, 5, 6}) CHECK(a.pop() == want);

        a.push(9);
        a.merge(a);  // 和自己合并不改变元素
        CHECK(a.size() == 1 && a.pop() == 9 && a.empty());
    }

    // 4. 优先队列：适配层，接口转调二项堆
    void testPriorityQueue() {
        PriorityQueue<int> pq;  // 默认 std::less: 最小元素优先级最高
        for (int x : {5, 1, 9, 3, 7}) pq.push(x);
        CHECK(pq.size() == 5 && pq.top() == 1);
        pq.pop();
        CHECK(pq.top() == 3);

        PriorityQueue<int, std::greater<int>> a, b;  // 最大元素优先级最高
        for (int x : {5, 1, 9}) a.push(x);
        for (int x : {3, 7}) b.push(x);
        a.merge(b);
        CHECK(b.empty());
        for (int want : {9, 7, 5, 3, 1}) { CHECK(a.top() == want); a.pop(); }
        CHECK(a.empty());
    }

    // 5. 任务调度器：优先级大的优先 → 到达早的优先 → 编号小的优先
    void testTaskScheduler() {
        TaskScheduler s;
        s.addTask({1, "完成实验报告", 3, 0, 30});
        s.addTask({2, "修复程序 bug", 5, 5, 20});
        s.addTask({3, "回复老师邮件", 3, 1, 10});
        CHECK(s.waiting() == 3 && s.peek().id == 2);          // 优先级 5 最高
        CHECK(s.runNext().id == 2 && s.time() == 20);         // 执行任务 2，用时 20
        CHECK(s.peek().id == 1);                              // 同为优先级 3，到达时刻 0 早于 1
        CHECK(s.runNext().id == 1 && s.runNext().id == 3);
        CHECK(s.empty() && s.time() == 60 && s.finished() == 3);

        TaskScheduler a, b;  // 合并两个调度器；同优先级、同到达时刻时编号小的优先
        a.addTask({12, "任务 C", 4, 0, 5});
        b.addTask({11, "任务 B", 4, 0, 5});
        a.mergeFrom(b);
        CHECK(b.empty() && a.waiting() == 2 && a.peek().id == 11);
    }

    int m_checks = 0;  // 已执行的检查次数
};

int main() {
    std::cout << "========== 二进制堆（二项堆）单元测试 ==========" << std::endl;
    HeapTester tester;
    tester.runAll();
    return 0;
}