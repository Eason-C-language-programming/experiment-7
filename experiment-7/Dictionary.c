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
	if (L == NULL) {
		printf("列表未初始化！\n");
		return;
	}
	if (w.word[0] >= 'A' && w.word[0]<='Z'){
		w.word[0]=w.word[0]+32; //转换为小写字母
	}
	Node* check = (Node*)malloc(sizeof(Node));
	if (check == NULL) {
		printf("检查内存分配失败！\n");
		return;
	}
	check->next = L->head;
	while (check != NULL) {
		if(strcmp(check->data.word,w.word)==0){
			printf("单词已存在，插入失败！\n");
			free(check);
			return;
		}
		check = check->next;
	}
	Node* newNode = (Node*)malloc(sizeof(Node));
	if (newNode == NULL) {
		printf("内存分配失败！");
		return;
	}
	
	newNode->data = w;
	newNode->next = L->head;

	Node* prev = NULL;
	Node* curr = L->head;

	while(curr != NULL && strcmp(curr->data.word, w.word) < 0) {// 找到第一个大于等于 w.word 的位置
		prev = curr;
		curr = curr->next;
	}
	if(prev == NULL){
		L->head = newNode;
	}else{
		newNode->next = curr;
		prev->next = newNode;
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
=======
	printf("单词插入成功！\n");
}

//显示单词信息
void DisplayWord(SortList* L) {
	if (L == NULL) {
		printf("列表未初始化！\n");
		return;
	}
	Node* curr = L->head;
	for(int i = 0; i < L->length; i++) {
		printf("第%d个单词\n", i+1);
		printf("单词: %s\n", curr->data.word);
		printf("词性: %s  ", curr->data.partOfSpeech);
		printf("中文释义: %s\n", curr->data.ChineseMeaning);
		printf("-----------------------\n");
		curr = curr->next;
	}
}

void FindWord(SortList* L, const char* target) {
	if (L == NULL) {
		printf("列表未初始化！\n");
		return;
	}
	int choice;
	printf("查找单词: %s\n", target);
	printf("1. 模糊查找\n");
	printf("2. 精确查找\n");
	printf("请输入您的选择: ");
	scanf("%d", &choice);
	getchar(); // 清除缓冲区换行符
	Node* curr = L->head;
	
	switch(choice){
		case 1:
			while (curr != NULL) {
				if (strstr(curr->data.word, target) != NULL) {
					printf("找到单词: %s\n", curr->data.word);
					printf("词性: %s  ", curr->data.partOfSpeech);
					printf("中文释义: %s\n", curr->data.ChineseMeaning);
					printf("-----------------------\n");
				}
			}
			break;
		case 2:
			while (curr != NULL) {
				if (strcmp(curr->data.word, target) == 0) {
					printf("找到单词: %s\n", curr->data.word);
					printf("词性: %s  ", curr->data.partOfSpeech);
					printf("中文释义: %s\n", curr->data.ChineseMeaning);
					printf("-----------------------\n");
				}
			}
			break;
		default:
			printf("无效选择！\n");
			FindWord(L, target); // 递归调用
			break;
	}
	return;
}





>>>>>>> 082b198a36919bc1577f44e12b99f1bc765e75b8
