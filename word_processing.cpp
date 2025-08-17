#include "word_processing.h"
#include <iostream>
#include <fstream>
#include <cwchar> // 包含 iswalnum
#include <clocale>
#include <iomanip>
#include <cstdlib>

// 动态数组扩容函数
void resizeArray(doneWord*& array, int& capacity)
{
    capacity *= 2; // 容量翻倍
    doneWord* newArray = new doneWord[capacity];

    // 复制旧数据到新数组，一定要先复制再删除！！！
    for (int i = 0; i < capacity / 2; ++i)
    {
        newArray[i] = array[i];
    }

    delete[] array; // 删除旧数组
    array = newArray; // 指向扩容后的数组
}

// 清理单词，去除标点符号
std::string cleanWord(const std::string& word)
{
    std::string cleanedWord;
    for (wchar_t ch : word)
    {
        // 检查字符值范围
        if (ch >= 0 && ch <= 255 && iswalnum(ch))
        {
            cleanedWord += ch;
        }
    }
    return cleanedWord;
}

// 判断单词是否无效
bool wordNeglect(const std::string& word, const std::set<std::string>& wordSet)
{
    return wordSet.find(word) != wordSet.end();
}

// 排出高频单词
doneWord* topWordlist(doneWord* doneWordlist, int size)
{
    doneWord* topWordlist = new doneWord[size];
    for (int i = 0; i < size; i++)
    {
        topWordlist[i] = doneWordlist[i];
    }
    // 使用冒泡排序按频率降序排列
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - 1 - i; j++)
        {
            if (topWordlist[j].count < topWordlist[j + 1].count)
            {
                // 交换
                doneWord temp = topWordlist[j];
                topWordlist[j] = topWordlist[j + 1];
                topWordlist[j + 1] = temp;
            }
        }
    }
    return topWordlist;
}

int align(doneWord* topWordlist, int N)
{
    int i = 1;
    while (1)
    {
        if (topWordlist[N - 1 + i].count == topWordlist[N - 1].count)
        {
            i++;
        }
        else
        {
            return N - 1 + i;//区分用户要求的个数和单词的下标不同
        }
    }
}

//封装函数，实现多文件多次处理
void processFile(const std::set<std::string>& wordSet, int N)
{
    // 文件的打开
    std::string filename;
    std::cout << "请输入您的文件名: " << std::endl;
    std::cin >> filename;
    std::ifstream inputFile(filename.c_str());
    if (!inputFile.is_open())
    {
        std::cout << "无法打开文件" << std::endl;
        return;
    }

    int capacity = 50; // 初始动态分配的内存空间
    int size = 0; // 当前分割得到的单词数量
    doneWord* doneWordlist = new doneWord[capacity]; // 动态分配初始空间

    // 文件的读取，采取逐行读取的方式
    std::string line;
    while (std::getline(inputFile, line))
    {
        // 逐行读取文件
        std::string word;
        for (wchar_t ch : line)
        {
            // 检查字符值范围
            if (ch >= 0 && ch <= 255 && iswalnum(ch))
            {
                word += towlower(ch); // 转换为小写以统一格式
            }
            else if (!word.empty())
            {
                // 遇到非字母数字且当前单词不为空
                std::string cleanedWord = cleanWord(word); // 处理单词，实现对于标点符号等非字母字符的清理
                if (!cleanedWord.empty())
                {
                    // 如果清理后单词不为空，检查单词是否已经存在且不是无效单词
                    bool found = false;
                    bool isNeglect = wordNeglect(cleanedWord, wordSet);
                    if (!isNeglect)
                    {
                        for (int i = 0; i < size; ++i)
                        {
                            if (doneWordlist[i].word == cleanedWord)
                            {
                                doneWordlist[i].count++;
                                found = true;
                                break;
                            }
                        }

                        // 如果单词不存在，添加到列表中
                        if (!found)
                        {
                            if (size >= capacity)
                            {
                                resizeArray(doneWordlist, capacity);
                            }
                            doneWordlist[size].word = cleanedWord;
                            doneWordlist[size].count = 1;
                            size++;
                        }
                    }
                }
                word.clear(); // 清空当前单词
            }
        }

        // 处理行末的单词，和上述流程类似
        if (!word.empty())
        {
            std::string cleanedWord = cleanWord(word);
            if (!cleanedWord.empty())
            {
                bool found = false;
                bool isNeglect = wordNeglect(cleanedWord, wordSet);
                if (!isNeglect)
                {
                    for (int i = 0; i < size; ++i)
                    {
                        if (doneWordlist[i].word == cleanedWord)
                        {
                            doneWordlist[i].count++;
                            found = true;
                            break;
                        }
                    }

                    if (!found)
                    {
                        if (size >= capacity)
                        {
                            resizeArray(doneWordlist, capacity);
                        }
                        doneWordlist[size].word = cleanedWord;
                        doneWordlist[size].count = 1;
                        size++;
                    }
                }
            }
        }
    }

    inputFile.close(); // 关闭文件

    // 调用一次 topWordlist 函数
    doneWord* topWordsList = topWordlist(doneWordlist, size);

    // 获取最大宽度（为了输出时实现对齐，通过遍历 topWordlist 数组，获得单词和数字的最大长度）
    int maxWidth_num = 0;
    int maxWidth_word = 0;
    for (int i = 0; i < size; i++)
    {
        int width_num = std::to_string(doneWordlist[i].count).length();
        int width_word = (doneWordlist[i].word).length();
        if (width_num > maxWidth_num)
        {
            maxWidth_num = width_num;
        }
        if (width_word > maxWidth_word)
        {
            maxWidth_word = width_word;
        }
    }
    // 获取同频率的单词
    int M = align(topWordsList, N);

    // 输出格式化后的内容
    std::ofstream out; // 定义一个输出流对象
    out.open("output.txt", std::ios::app); // 以追加模式打开文件
    if (!out.is_open())
    {
        std::cout << "文件打开错误！";
    }
    else
    {
        //输出到文件与控制台
        out << std::endl << "处理文件: " << filename << std::endl;
        out << "下面是这篇文章中出现频率最高的" << N << "个单词" << std::endl;
        std::cout << "处理文件: " << filename << std::endl;
        std::cout << "下面是这篇文章中出现频率最高的" << N << "个单词" << std::endl;
        for (int i = 0; i < M; i++)
        {
            out << std::right << std::setw(3) << i + 1 << "." << std::left << std::setw(maxWidth_word) << topWordsList[i].word
                << " 出现频率: " << std::right << std::setw(maxWidth_num) << topWordsList[i].count << std::endl;
            std::cout << std::right << std::setw(3) << i + 1 << "." << std::left << std::setw(maxWidth_word) << topWordsList[i].word
                << " 出现频率: " << std::right << std::setw(maxWidth_num) << topWordsList[i].count << std::endl;
            if (i == N - 1 && M != N)
            {
                out << "\n除了上述 " << N << " 个单词之外,还有以下单词和它们同频率" << std::endl;
                std::cout << "\n除了上述 " << N << " 个单词之外,还有以下单词和它们同频率" << std::endl;
            }
        }
        std::cout << std::endl; // 添加分隔

    }

    // 释放动态分配的内存
    delete[] doneWordlist;
    delete[] topWordsList;
}