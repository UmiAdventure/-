#include <iostream>
#include <cassert>
#pragma once

// interfaces of Dynamic Array class DArray
class DArray {
public:
    DArray(); // default constructor
    DArray(int nSize, double dValue = 0); // set an array with default values
    DArray(const DArray& arr); // copy constructor
    ~DArray(); // deconstructor

    void Print() const; // print the elements of the array

    int GetSize() const; // get the size of the array
    void SetSize(int nSize); // set the size of the array

    const double& GetAt(int nIndex) const; // get an element at an index
    void SetAt(int nIndex, double dValue); // set the value of an element

    double& operator[](int nIndex); // overload operator '[]'
    const double& operator[](int nIndex) const; // overload operator '[]'

    void PushBack(double dValue); // add a new element at the end of the array
    void DeleteAt(int nIndex); // delete an element at some index
    void InsertAt(int nIndex, double dValue); // insert a new element at some index

    DArray& operator = (const DArray& arr); //overload operator '='

private:
    double* m_pData; // the pointer to the array memory
    int m_nSize; // the size of the array

private:
    void Init(); // initilize the array
    void Free(); // free the array
};

// 默认构造函数
DArray::DArray() {
    Init();
}

// 设置数组大小并赋默认值
DArray::DArray(int nSize, double dValue) {
    m_nSize = nSize;
    m_pData = new double[nSize];
    for (int i = 0; i < nSize; ++i) {
        m_pData[i] = dValue;
    }
}

// 拷贝构造函数
DArray::DArray(const DArray& arr) {
    m_nSize = arr.m_nSize;
    m_pData = new double[m_nSize];
    for (int i = 0; i < m_nSize; ++i) {
        m_pData[i] = arr.m_pData[i];
    }
}

// 析构函数
DArray::~DArray() {
    Free();
}

// 打印数组元素
void DArray::Print() const {
    for (int i = 0; i < m_nSize; ++i) {
        std::cout << m_pData[i] << " ";
    }
    std::cout << std::endl;
}

// 获取数组大小
int DArray::GetSize() const {
    return m_nSize;
}

// 设置数组大小
void DArray::SetSize(int nSize) {
    double* newData = new double[nSize];
    int copySize = (nSize < m_nSize)? nSize : m_nSize;
    for (int i = 0; i < copySize; ++i) {
        newData[i] = m_pData[i];
    }
    delete[] m_pData;
    m_pData = newData;
    m_nSize = nSize;
}

// 获取指定索引的元素
const double& DArray::GetAt(int nIndex) const {
    assert(nIndex >= 0 && nIndex < m_nSize);
    return m_pData[nIndex];
}

// 设置指定索引元素的值
void DArray::SetAt(int nIndex, double dValue) {
    assert(nIndex >= 0 && nIndex < m_nSize);
    m_pData[nIndex] = dValue;
}

// 重载 [] 运算符（非 const 版本）
double& DArray::operator[](int nIndex) {
    assert(nIndex >= 0 && nIndex < m_nSize);
    return m_pData[nIndex];
}

// 重载 [] 运算符（const 版本）
const double& DArray::operator[](int nIndex) const {
    assert(nIndex >= 0 && nIndex < m_nSize);
    return m_pData[nIndex];
}

// 在数组末尾添加元素
void DArray::PushBack(double dValue) {
    SetSize(m_nSize + 1);
    m_pData[m_nSize - 1] = dValue;
}

// 删除指定索引的元素
void DArray::DeleteAt(int nIndex) {
    assert(nIndex >= 0 && nIndex < m_nSize);
    for (int i = nIndex; i < m_nSize - 1; ++i) {
        m_pData[i] = m_pData[i + 1];
    }
    SetSize(m_nSize - 1);
}

// 在指定索引插入元素
void DArray::InsertAt(int nIndex, double dValue) {
    assert(nIndex >= 0 && nIndex <= m_nSize);
    SetSize(m_nSize + 1);
    for (int i = m_nSize - 1; i > nIndex; --i) {
        m_pData[i] = m_pData[i - 1];
    }
    m_pData[nIndex] = dValue;
}

// 重载赋值运算符
DArray& DArray::operator = (const DArray& arr) {
    if (this != &arr) {
        Free();
        m_nSize = arr.m_nSize;
        m_pData = new double[m_nSize];
        for (int i = 0; i < m_nSize; ++i) {
            m_pData[i] = arr.m_pData[i];
        }
    }
    return *this;
}

// 初始化数组
void DArray::Init() {
    m_nSize = 0;
    m_pData = nullptr;
}

// 释放数组内存
void DArray::Free() {
    delete[] m_pData;
    m_pData = nullptr;
    m_nSize = 0;
}

    