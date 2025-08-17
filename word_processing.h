#ifndef WORD_PROCESSING_H
#define WORD_PROCESSING_H

#include <string>
#include <set>

// 定义结构体 doneWord，储存单词和出现频率
struct doneWord
{
    std::string word;
    int count = 0;
};

//封装函数，实现多文件处理
void processFile(const std::set<std::string>& wordSet, int N);

// 动态数组扩容函数，辅助new，delete语言的使用，同时避免越界
void resizeArray(doneWord*& array, int& capacity);

// 清理单词，去除标点符号
std::string cleanWord(const std::string& word);

// 判断无效单词
bool wordNeglect(const std::string& word, const std::set<std::string>& wordSet);

// 按照频率筛选出单词
doneWord* topWordlist(doneWord* doneWordlist, int size);

//找出并列频率的单词
int align(doneWord* topWordlist, int N);

#endif // WORD_PROCESSING_H#pragma once
