// ============================================================
// 文件: BinomialHeap.h
// 内容: 二进制堆（二项堆）抽象数据类型的 C++ 模板实现
// 课程: 数据结构课程设计 —— 二进制堆及其应用
// 标准: C++17
// ============================================================
#ifndef BINOMIAL_HEAP_H
#define BINOMIAL_HEAP_H

#include <cstddef>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

// ------------------------------------------------------------
// ADT  BinomialHeap( T, Compare )
//
//  数据对象: 由若干棵二项树 B0, B1, B2, ... 组成的森林，
//            森林中任意两棵树的度数互不相同，且每棵树都满足
//            最小堆序（父亲的关键字不大于孩子的关键字）。
//
//  基本操作:
//    empty()            判断堆是否为空
//    size()             返回元素个数
//    top()              取堆顶（最小）元素
//    push(value)        插入一个元素
//    pop()              删除并返回堆顶元素
//    merge(other)       把另一个堆合并进来
//    clear()            清空
//    swap(other)        交换两个堆
//    print(os)          打印森林结构（调试、演示用）
//    validate()         检查堆的性质是否成立（测试用）
// ------------------------------------------------------------
template <typename T, typename Compare = std::less<T>>
class BinomialHeap {
public:
    // 二项树的结点
    struct Node {
        T key;                        // 关键字
        int degree;                   // 度数（孩子个数）
        Node* parent;                 // 父结点指针，根结点为 nullptr
        std::vector<Node*> children;  // 孩子结点指针（度数依次为 0,1,...,degree-1）

        explicit Node(const T& k) : key(k), degree(0), parent(nullptr) {}
    };

    // ---------------- 构造函数、析构函数、拷贝控制 ----------------

    BinomialHeap() : m_size(0) {}

    explicit BinomialHeap(const Compare& cmp) : m_size(0), m_cmp(cmp) {}

    // 拷贝构造：把 other 的每一棵树都复制一份
    BinomialHeap(const BinomialHeap& other) : m_size(other.m_size), m_cmp(other.m_cmp) {
        m_trees.resize(other.m_trees.size(), nullptr);
        for (std::size_t d = 0; d < other.m_trees.size(); ++d) {
            if (other.m_trees[d] != nullptr) {
                m_trees[d] = cloneTree(other.m_trees[d]);
            }
        }
    }

    // 移动构造：直接把森林数组“搬”过来，other 变成空堆
    BinomialHeap(BinomialHeap&& other) noexcept
        : m_trees(std::move(other.m_trees)), m_size(other.m_size), m_cmp(std::move(other.m_cmp)) {
        other.m_trees.clear();
        other.m_size = 0;
    }

    // 赋值运算符（拷贝并交换写法，同时支持拷贝赋值和移动赋值）
    BinomialHeap& operator=(BinomialHeap other) {
        swap(other);
        return *this;
    }

    ~BinomialHeap() { clear(); }

    // ---------------- 基本操作 ----------------

    bool empty() const { return m_size == 0; }

    std::size_t size() const { return m_size; }

    // 取堆顶元素：森林中所有根结点的最小关键字
    const T& top() const {
        if (m_size == 0) {
            throw std::out_of_range("BinomialHeap::top(): 堆为空");
        }
        return findMinRoot()->key;
    }

    // 插入：新建一个度数为 0 的结点，放进森林（相当于向有序表里加一棵 B0）
    void push(const T& value) {
        addTree(new Node(value));
        ++m_size;
    }

    // 删除并返回最小元素
    T pop() {
        if (m_size == 0) {
            throw std::out_of_range("BinomialHeap::pop(): 堆为空");
        }
        // (1) 在森林的所有根结点中找出最小的一个
        int index = -1;
        Node* minRoot = nullptr;
        for (std::size_t d = 0; d < m_trees.size(); ++d) {
            if (m_trees[d] != nullptr &&
                (minRoot == nullptr || m_cmp(m_trees[d]->key, minRoot->key))) {
                minRoot = m_trees[d];
                index = static_cast<int>(d);
            }
        }
        // (2) 把最小根所在的二项树从森林中摘下来
        m_trees[index] = nullptr;
        // (3) 该根的孩子度数依次为 0,1,...,index-1，把它们逐一放回森林
        T result = minRoot->key;
        for (Node* child : minRoot->children) {
            child->parent = nullptr;
            addTree(child);
        }
        // (4) 释放根结点（孩子已经是森林里独立的树，不会被删掉）
        delete minRoot;
        --m_size;
        return result;
    }

    // 合并：把 other 中的所有元素并入本堆，other 变成空堆
    void merge(BinomialHeap& other) {
        if (this == &other) {
            return;
        }
        for (std::size_t d = 0; d < other.m_trees.size(); ++d) {
            if (other.m_trees[d] != nullptr) {
                addTree(other.m_trees[d]);
            }
        }
        other.m_trees.clear();
        m_size += other.m_size;
        other.m_size = 0;
    }

    void clear() {
        for (Node* root : m_trees) {
            destroyTree(root);
        }
        m_trees.clear();
        m_size = 0;
    }

    void swap(BinomialHeap& other) noexcept {
        m_trees.swap(other.m_trees);
        std::swap(m_size, other.m_size);
        std::swap(m_cmp, other.m_cmp);
    }

    // 打印森林结构，例: B0: 1    B2: 3(8, 5(9))
    void print(std::ostream& os = std::cout) const {
        if (m_size == 0) {
            os << "(空堆)" << std::endl;
            return;
        }
        for (std::size_t d = 0; d < m_trees.size(); ++d) {
            if (m_trees[d] != nullptr) {
                os << "B" << d << ": ";
                printTree(m_trees[d], os);
                os << std::endl;
            }
        }
    }

    // 检查二项堆的各项性质是否成立（主要给测试程序用）
    bool validate() const {
        std::size_t total = 0;
        for (std::size_t d = 0; d < m_trees.size(); ++d) {
            const Node* root = m_trees[d];
            if (root == nullptr) {
                continue;
            }
            if (root->degree != static_cast<int>(d) || root->parent != nullptr) {
                return false;
            }
            if (!checkTree(root, total)) {
                return false;
            }
        }
        return total == m_size;
    }

private:
    // 链接两棵度数相同的二项树，返回新树的根（关键字较小者作根）
    Node* linkTrees(Node* a, Node* b) {
        if (m_cmp(b->key, a->key)) {
            std::swap(a, b);
        }
        a->children.push_back(b);
        b->parent = a;
        a->degree = static_cast<int>(a->children.size());
        return a;
    }

    // 把一棵二项树放进森林：如果该度数已经有树，就和它链接成度数加一的新树，
    // 像二进制加法一样一直“进位”下去
    void addTree(Node* tree) {
        int d = tree->degree;
        while (true) {
            if (static_cast<std::size_t>(d) >= m_trees.size()) {
                m_trees.resize(d + 1, nullptr);
            }
            if (m_trees[d] == nullptr) {
                m_trees[d] = tree;
                return;
            }
            Node* other = m_trees[d];
            m_trees[d] = nullptr;
            tree = linkTrees(tree, other);
            d = tree->degree;
        }
    }

    const Node* findMinRoot() const {
        const Node* best = nullptr;
        for (const Node* root : m_trees) {
            if (root != nullptr && (best == nullptr || m_cmp(root->key, best->key))) {
                best = root;
            }
        }
        return best;
    }

    // 深拷贝一棵以 t 为根的子树
    static Node* cloneTree(const Node* t) {
        Node* copy = new Node(t->key);
        for (const Node* child : t->children) {
            Node* childCopy = cloneTree(child);
            childCopy->parent = copy;
            copy->children.push_back(childCopy);
        }
        copy->degree = static_cast<int>(copy->children.size());
        return copy;
    }

    // 递归释放一棵子树
    static void destroyTree(Node* t) {
        if (t == nullptr) {
            return;
        }
        for (Node* child : t->children) {
            destroyTree(child);
        }
        delete t;
    }

    // 括号表示法打印一棵树: 根(孩子1, 孩子2, ...)
    static void printTree(const Node* t, std::ostream& os) {
        os << t->key;
        if (!t->children.empty()) {
            os << "(";
            for (std::size_t i = 0; i < t->children.size(); ++i) {
                if (i > 0) {
                    os << ", ";
                }
                printTree(t->children[i], os);
            }
            os << ")";
        }
    }

    // 检查以 t 为根的树：度数、父子关系、堆序，并把结点数累加到 count
    bool checkTree(const Node* t, std::size_t& count) const {
        ++count;
        if (t->degree != static_cast<int>(t->children.size())) {
            return false;
        }
        for (std::size_t i = 0; i < t->children.size(); ++i) {
            const Node* child = t->children[i];
            if (child == nullptr || child->parent != t) {
                return false;
            }
            if (child->degree != static_cast<int>(i)) {
                return false;
            }
            if (m_cmp(child->key, t->key)) {
                return false;  // 孩子比父亲还小，违反堆序
            }
            if (!checkTree(child, count)) {
                return false;
            }
        }
        return true;
    }

private:
    std::vector<Node*> m_trees;  // 森林: m_trees[d] 指向度数为 d 的二项树根，没有则为 nullptr
    std::size_t m_size;          // 元素个数
    Compare m_cmp;               // 比较器
};

#endif  // BINOMIAL_HEAP_H