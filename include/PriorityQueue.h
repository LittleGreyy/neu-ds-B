// ============================================================
// 文件: PriorityQueue.h
// 内容: 用二项堆实现的优先队列（接口风格仿照 STL 的 priority_queue）
// 标准: C++17
// ============================================================
#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <cstddef>
#include <functional>
#include <iostream>

#include "BinomialHeap.h"

// ------------------------------------------------------------
// 优先队列 ADT: 底层直接复用二项堆的基本运算
//   push(value)  入队
//   pop()        优先级最高的元素出队
//   top()        取优先级最高的元素
//   merge(other) 合并两个优先队列（二项堆特有的优势）
//   empty() / size() / clear() / print(os)
// ------------------------------------------------------------
template <typename T, typename Compare = std::less<T>>
class PriorityQueue {
public:
    PriorityQueue() {}

    explicit PriorityQueue(const Compare& cmp) : m_heap(cmp) {}

    bool empty() const { return m_heap.empty(); }

    std::size_t size() const { return m_heap.size(); }

    const T& top() const { return m_heap.top(); }

    void push(const T& value) { m_heap.push(value); }

    void pop() { m_heap.pop(); }

    void merge(PriorityQueue& other) { m_heap.merge(other.m_heap); }

    void clear() { m_heap.clear(); }

    void print(std::ostream& os = std::cout) const { m_heap.print(os); }

private:
    BinomialHeap<T, Compare> m_heap;  // 底层容器：二项堆
};

#endif  // PRIORITY_QUEUE_H