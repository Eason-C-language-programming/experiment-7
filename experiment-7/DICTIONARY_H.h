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

void ListInsert(LinkedList* L, Word w);


#endif // !DICTIONARY_H
