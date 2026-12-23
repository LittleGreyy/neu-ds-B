// ============================================================
// 文件: main.cpp
// 内容: 二进制堆（二项堆）课程设计的主程序
//       直接运行进入交互菜单；带参数 demo 运行时依次执行全部演示
//       编译: g++ -std=c++17 -Iinclude src/main.cpp -o binheap
// 标准: C++17
// ============================================================
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "BinomialHeap.h"
#include "PriorityQueue.h"
#include "TaskScheduler.h"

using namespace std;

// ---------------- 输出辅助 ----------------

void printLine(char c = '=', int n = 62) {
    cout << string(n, c) << endl;
}

void printTitle(const string& title) {
    printLine();
    cout << title << endl;
    printLine();
}

// ---------------- 演示一：基本操作 ----------------

void demoBasic() {
    printTitle("演示一  整数堆的基本操作");

    BinomialHeap<int> heap;
    int data[] = {41, 17, 25, 8, 33, 19, 52, 4, 12, 7};
    int n = static_cast<int>(sizeof(data) / sizeof(data[0]));

    cout << "依次插入: ";
    for (int i = 0; i < n; ++i) {
        cout << data[i] << " ";
    }
    cout << endl << endl;

    for (int i = 0; i < n; ++i) {
        heap.push(data[i]);
        cout << "插入 " << data[i] << " 后: 堆顶 = " << heap.top()
             << ", 元素个数 = " << heap.size() << endl;
        if (i == 5) {
            cout << "此时森林结构:" << endl;
            heap.print();
            cout << "说明: 元素个数 6 的二进制是 110, 所以森林里正好是 B2 和 B1 两棵树。" << endl;
        }
    }

    cout << endl << "全部插入后的森林结构:" << endl;
    heap.print();
    cout << "说明: 元素个数 " << heap.size() << " 的二进制是 1010, 对应 B3 和 B1 两棵树。" << endl;

    cout << endl << "依次取出堆顶元素: ";
    while (!heap.empty()) {
        cout << heap.pop() << " ";
    }
    cout << endl << "（可以看到取出的顺序是从小到大的）" << endl << endl;
}

// ---------------- 演示二：合并两个堆 ----------------

void demoMerge() {
    printTitle("演示二  合并两个二项堆");

    BinomialHeap<int> a;
    BinomialHeap<int> b;
    int da[] = {12, 7, 30, 2};
    int db[] = {9, 15, 4, 21, 18};

    for (int x : da) a.push(x);
    for (int x : db) b.push(x);

    cout << "堆 A (4 个元素):" << endl;
    a.print();
    cout << "堆 B (5 个元素):" << endl;
    b.print();

    a.merge(b);
    cout << "合并后 (9 个元素, 9 = 1001B, 对应 B3 和 B0):" << endl;
    a.print();
    cout << "堆 B 合并后元素个数 = " << b.size() << endl;

    cout << "从合并后的堆中依次取出: ";
    while (!a.empty()) {
        cout << a.pop() << " ";
    }
    cout << endl << endl;
}

// ---------------- 演示三：模板的通用性 ----------------

void demoGeneric() {
    printTitle("演示三  模板的通用性：字符串堆");

    BinomialHeap<string> words;
    words.push("pear");
    words.push("apple");
    words.push("orange");
    words.push("banana");
    words.push("grape");

    cout << "森林结构:" << endl;
    words.print();
    cout << "按字典序依次取出: ";
    while (!words.empty()) {
        cout << words.pop() << " ";
    }
    cout << endl << endl;
}

// ---------------- 演示四：应用——任务调度 ----------------

void demoApplication() {
    printTitle("演示四  应用：基于优先队列的任务调度");

    vector<Task> batchA = {
        {1, "打开电脑并检查编译环境", 2, 0, 5},
        {2, "完成数据结构实验报告", 4, 0, 45},
        {3, "回复老师的邮件", 3, 2, 10},
        {4, "整理今天的课堂笔记", 2, 5, 20},
    };
    vector<Task> batchB = {
        {5, "修复程序中的 bug", 5, 10, 30},
        {6, "备份课程设计源代码", 1, 0, 8},
        {7, "准备下午的小组讨论", 3, 12, 15},
    };

    TaskScheduler morning;
    morning.addTasks(batchA);
    TaskScheduler afternoon;
    afternoon.addTasks(batchB);

    cout << "上午到达的任务（4 个）:" << endl;
    morning.printWaiting();
    cout << "下午到达的任务（3 个）:" << endl;
    afternoon.printWaiting();

    morning.mergeFrom(afternoon);
    cout << "合并两个调度队列后，等待中的任务共 " << morning.waiting() << " 个:" << endl;
    morning.printWaiting();

    cout << "当前优先级最高的任务: [" << morning.peek().id << "] " << morning.peek().name << endl;
    cout << endl << "开始按优先级调度:" << endl;
    morning.runAll();
    cout << endl;
}

// ---------------- 交互菜单 ----------------

void printMenu() {
    printLine('-');
    cout << "        二进制堆（二项堆）课程设计" << endl;
    printLine('-');
    cout << "  1. 插入元素" << endl;
    cout << "  2. 取出最小元素 (pop)" << endl;
    cout << "  3. 查看堆顶元素 (top)" << endl;
    cout << "  4. 打印堆的森林结构" << endl;
    cout << "  5. 合并另一个堆" << endl;
    cout << "  6. 清空堆" << endl;
    cout << "  7. 任务调度应用演示" << endl;
    cout << "  8. 运行全部演示" << endl;
    cout << "  0. 退出" << endl;
    printLine('-');
    cout << "请选择操作: ";
}

void interactive() {
    BinomialHeap<int> heap;

    while (true) {
        printMenu();
        int choice;
        if (!(cin >> choice)) {
            break;  // 输入结束，退出程序
        }

        if (choice == 1) {
            int value;
            cout << "请输入要插入的整数: ";
            cin >> value;
            heap.push(value);
            cout << "插入成功，当前堆顶 = " << heap.top() << "，元素个数 = " << heap.size() << endl;
        } else if (choice == 2) {
            if (heap.empty()) {
                cout << "堆为空，无法取出元素。" << endl;
            } else {
                cout << "取出的最小元素是: " << heap.pop() << endl;
            }
        } else if (choice == 3) {
            if (heap.empty()) {
                cout << "堆为空。" << endl;
            } else {
                cout << "堆顶元素是: " << heap.top() << endl;
            }
        } else if (choice == 4) {
            cout << "当前森林结构:" << endl;
            heap.print();
        } else if (choice == 5) {
            BinomialHeap<int> other;
            int value;
            cout << "请输入另一个堆的元素（以 0 结束）: ";
            while (cin >> value && value != 0) {
                other.push(value);
            }
            heap.merge(other);
            cout << "合并完成，当前元素个数 = " << heap.size() << endl;
            heap.print();
        } else if (choice == 6) {
            heap.clear();
            cout << "堆已清空。" << endl;
        } else if (choice == 7) {
            demoApplication();
        } else if (choice == 8) {
            demoBasic();
            demoMerge();
            demoGeneric();
            demoApplication();
        } else if (choice == 0) {
            cout << "谢谢使用，再见！" << endl;
            break;
        } else {
            cout << "无效的选择，请重新输入。" << endl;
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "demo") {
        demoBasic();
        demoMerge();
        demoGeneric();
        demoApplication();
    } else {
        interactive();
    }
    return 0;
}