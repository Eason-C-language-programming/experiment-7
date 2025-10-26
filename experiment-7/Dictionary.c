#define _CRT_SECURE_NO_WARNINGS 1
#include "DICTIONARY_H.h"

void ListInit(SortList* L) {
	if (L == NULL) {
		printf("内存分配失败！\n");
		exit(-1);
	}
	L->head = NULL;
	L->length = 0;
}

void ListInsert(SortList* L, Word w) {
	Node* newNode = (Node*)malloc(sizeof(Node));
	if (newNode == NULL) {
		printf("内存分配失败！\n");
		exit(-1);
	}
	newNode->data = w;
	newNode->next = L->head;
	L->head = newNode;
	L->length++;
}

void InputWords(SortList* L) {
	int n;
	printf("请输入要添加的单词数量: ");
	scanf("%d", &n);
	getchar(); // 清除缓冲区换行符
	for (int i = 0; i < n; i++) {
		Word w;
		printf("请输入第 %d 个单词的信息:\n", i + 1);
		printf("单词: ");
		fgets(w.word, sizeof(w.word), stdin);
		w.word[strcspn(w.word, "\n")] = 0; // 去除换行符
		printf("词性: ");
		fgets(w.partOfSpeech, sizeof(w.partOfSpeech), stdin);
		w.partOfSpeech[strcspn(w.partOfSpeech, "\n")] = 0; // 去除换行符
		printf("中文释义: ");
		fgets(w.ChineseMeaning, sizeof(w.ChineseMeaning), stdin);
		w.ChineseMeaning[strcspn(w.ChineseMeaning, "\n")] = 0; // 去除换行符
		ListInsert(L, w);
	}
}

