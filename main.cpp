#include "word_processing.h"
#include <iostream>
#include <cstdlib>
#include <set>

int main()
{
    // 初始化无效单词集合，以下为常见的EnglishStopWord（英文停用词）
    //为了提高查找的效率，我们选用set代替数组
    std::set<std::string> wordSet;
    wordSet.insert("the");
    wordSet.insert("of");
    wordSet.insert("and");
    wordSet.insert("to");
    wordSet.insert("a");
    wordSet.insert("in");
    wordSet.insert("is");
    wordSet.insert("it");
    wordSet.insert("you");
    wordSet.insert("that");
    wordSet.insert("he");
    wordSet.insert("was");
    wordSet.insert("for");
    wordSet.insert("on");
    wordSet.insert("are");
    wordSet.insert("as");
    wordSet.insert("with");
    wordSet.insert("his");
    wordSet.insert("they");
    wordSet.insert("i");
    wordSet.insert("at");
    wordSet.insert("be");
    wordSet.insert("this");
    wordSet.insert("have");
    wordSet.insert("from");
    wordSet.insert("or");
    wordSet.insert("one");
    wordSet.insert("had");
    wordSet.insert("by");
    wordSet.insert("word");
    wordSet.insert("but");
    wordSet.insert("not");
    wordSet.insert("what");
    wordSet.insert("all");
    wordSet.insert("were");
    wordSet.insert("we");
    wordSet.insert("when");
    wordSet.insert("your");
    wordSet.insert("can");
    wordSet.insert("said");
    wordSet.insert("there");
    wordSet.insert("use");
    wordSet.insert("an");
    wordSet.insert("each");
    wordSet.insert("which");
    wordSet.insert("she");
    wordSet.insert("do");
    wordSet.insert("how");
    wordSet.insert("their");
    wordSet.insert("if");
    wordSet.insert("will");
    wordSet.insert("up");
    wordSet.insert("other");
    wordSet.insert("about");
    wordSet.insert("out");
    wordSet.insert("many");
    wordSet.insert("then");
    wordSet.insert("them");
    wordSet.insert("these");
    wordSet.insert("so");
    wordSet.insert("some");
    wordSet.insert("her");
    wordSet.insert("would");
    wordSet.insert("make");
    wordSet.insert("like");
    wordSet.insert("him");
    wordSet.insert("into");
    wordSet.insert("time");
    wordSet.insert("has");
    wordSet.insert("look");
    wordSet.insert("two");
    wordSet.insert("more");
    wordSet.insert("write");
    wordSet.insert("go");
    wordSet.insert("see");
    wordSet.insert("number");
    wordSet.insert("no");
    wordSet.insert("way");
    wordSet.insert("could");
    wordSet.insert("people");
    wordSet.insert("my");
    wordSet.insert("than");
    wordSet.insert("first");
    wordSet.insert("water");
    wordSet.insert("been");
    wordSet.insert("call");
    wordSet.insert("who");
    wordSet.insert("oil");
    wordSet.insert("its");
    wordSet.insert("now");
    wordSet.insert("find");
    wordSet.insert("long");
    wordSet.insert("down");
    wordSet.insert("day");
    wordSet.insert("did");
    wordSet.insert("get");
    wordSet.insert("come");
    wordSet.insert("made");
    wordSet.insert("may");
    wordSet.insert("part");

    bool continueProcessing = true;

    while (continueProcessing)
    {
        system("cls");
        int N = 0;
        std::cout << "您希望输出多少个高频词汇呢?" << std::endl;
        std::cin >> N;
        system("cls");
        processFile(wordSet, N);

        // 询问用户是否继续处理另一个文件
        std::cout << "是否继续处理另一个文件？(y/n)" << std::endl;
        std::string choice;
        std::cin >> choice;
        if (choice != "y" && choice != "Y")
        {
            continueProcessing = false;
        }
    }

    std::cout << "感谢您的使用！" << std::endl << "From 林，朱，高";

    return 0;
}