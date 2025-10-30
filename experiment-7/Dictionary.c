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



// 输入多个单词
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

// 链表排序
void SortListByWord(SortList* L) {
	if (L->length < 2) return; // 少于两个元素无需排序
	for (Node* i = L->head; i != NULL; i = i->next) {
		for (Node* j = i->next; j != NULL; j = j->next) {
			if (strcmp(i->data.word, j->data.word) > 0) {
				Word temp = i->data;
				i->data = j->data;
				j->data = temp;
			}
		}
	}
}

// 插入单词
void InsertWord(SortList* L, Word w) {
	Node* newNode = (Node*)malloc(sizeof(Node));
	if (newNode == NULL) {
		printf("内存分配失败！\n");
		exit(-1);
	}
	newNode->next = NULL;
	newNode->data = w;
	if (L->head == NULL || strcmp(w.word, L->head->data.word) < 0) {
		newNode->next = L->head;
		L->head = newNode;
	} else {
		Node* current = L->head;
		while (current->next != NULL && strcmp(current->next->data.word, w.word) < 0) {
			current = current->next;
		}
		newNode->next = current->next;
		current->next = newNode;
	}
	L->length++;
}

// 显示单词
void DisplayWords(SortList* L) {
	if (L == NULL) {
		printf("链表未初始化！\n");
		return;
	}
	Node* current = L->head;
	while (current != NULL) {
		printf("%s  %s  %s\n", current->data.word, current->data.partOfSpeech, current->data.ChineseMeaning);
		current = current->next;
	}
}

// 查找单词