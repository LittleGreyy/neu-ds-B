// ============================================================
// 文件: TaskScheduler.h
// 内容: 二进制堆的简单应用 —— 基于优先队列的任务调度器
// 标准: C++17
// ============================================================
#ifndef TASK_SCHEDULER_H
#define TASK_SCHEDULER_H

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "PriorityQueue.h"

// 一个待执行的任务
struct Task {
    int id = 0;           // 任务编号
    std::string name;     // 任务名称
    int priority = 0;     // 优先级（数字越大越先执行）
    int arrive = 0;       // 到达时刻（分钟）
    int duration = 0;     // 需要执行的时间（分钟）
};

// 输出任务信息（供 BinomialHeap::print 打印森林结构时使用）
inline std::ostream& operator<<(std::ostream& os, const Task& t) {
    os << "[" << t.id << "]" << t.name << "(优先级" << t.priority << ")";
    return os;
}

// 任务比较器。二项堆把比较器认为“最小”的元素放在堆顶，
// 所以这里让越优先的任务在比较器看来越小：
//   优先级数字大的优先；优先级相同时先到达的优先；再相同则编号小的优先
struct TaskCompare {
    bool operator()(const Task& a, const Task& b) const {
        if (a.priority != b.priority) {
            return a.priority > b.priority;
        }
        if (a.arrive != b.arrive) {
            return a.arrive < b.arrive;
        }
        return a.id < b.id;
    }
};

// ------------------------------------------------------------
// 任务调度器：任务按优先级排队，每次取出优先级最高的任务执行
// ------------------------------------------------------------
class TaskScheduler {
public:
    TaskScheduler() : m_time(0), m_finished(0) {}

    // 加入一个任务
    void addTask(const Task& t) { m_queue.push(t); }

    // 批量加入任务
    void addTasks(const std::vector<Task>& tasks) {
        for (const Task& t : tasks) {
            m_queue.push(t);
        }
    }

    // 把另一个调度器中等待的任务合并过来（底层调用二项堆的 merge）
    void mergeFrom(TaskScheduler& other) { m_queue.merge(other.m_queue); }

    // 查看当前优先级最高的任务
    const Task& peek() const { return m_queue.top(); }

    bool empty() const { return m_queue.empty(); }

    std::size_t waiting() const { return m_queue.size(); }

    int time() const { return m_time; }          // 已经累计执行的时间
    int finished() const { return m_finished; }  // 已经完成的任务数

    // 取出并执行一个优先级最高的任务
    Task runNext() {
        Task t = m_queue.top();
        m_queue.pop();
        m_time += t.duration;
        ++m_finished;
        return t;
    }

    // 依次执行全部任务，打印调度过程
    void runAll(std::ostream& os = std::cout) {
        if (m_queue.empty()) {
            os << "  没有等待执行的任务。" << std::endl;
            return;
        }
        while (!m_queue.empty()) {
            int start = m_time;
            Task t = runNext();
            os << "  第 " << start << " ~ " << m_time << " 分钟: 执行任务 [" << t.id << "] "
               << t.name << "（优先级 " << t.priority << "，到达时刻 " << t.arrive << "）"
               << std::endl;
        }
        os << "  全部完成，共执行 " << m_finished << " 个任务，总用时 " << m_time << " 分钟。" << std::endl;
    }

    // 打印等待队列中二项堆的森林结构
    void printWaiting(std::ostream& os = std::cout) const { m_queue.print(os); }

private:
    PriorityQueue<Task, TaskCompare> m_queue;  // 等待队列
    int m_time;                                // 累计执行时间（分钟）
    int m_finished;                            // 已完成任务数
};

#endif  // TASK_SCHEDULER_H