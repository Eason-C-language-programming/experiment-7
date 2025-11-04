#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct Word {
	char word[50]; //英语单词
	char partOfSpeech[10]; //词性
	char ChineseMeaning[100]; //中文释义

}Word;

typedef struct Node {
	Word data;
	struct Node* next;
}Node, * LinkedList;

typedef struct {
	LinkedList head;
	int length;
}SortList;


// 初始化链表
void ListInit(SortList* L);

// 输入多个单词
void InputWords(SortList* L);

// 链表排序（主要用于输入多个单词后按照字母顺序排序）
void SortListByWord(SortList* L);

// 插入单词
void InsertWord(SortList* L, Word w);

// 显示单词
void DisplayWords(SortList* L);

// 查找单词
void FindWord(SortList* L, const char* target);

// 删除单词
void DeleteWord(SortList* L, const char* target);

//保存单词到文件
void SaveToFile(SortList* L, const char* filename);

// 从文件加载单词
SortList* LoadFromFile(const char* filename);

// 释放链表内存
void FreeList(SortList* L);

// 修改单词
void ModifyWord(SortList* L, const char* target, Word newWord);

// 单词强制转换成小写字母
void ToLowerCase(char* str);

// 选择首字母为a c e f的单词并保存到文件
void SelectWordsSaveToFile(SortList* L, const char* filename);

// 只添加到链表而不保存
void InsertWordWithoutSave(SortList* L, Word w);

// 静默插入单词
void InsertWordSilent(SortList* L, Word w);
#endif // !DICTIONARY_H
