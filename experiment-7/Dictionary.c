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
		ToLowerCase(w.word); // 转换为小写字母
		if(w.word[0]!='a'&&w.word[0]!='b'&&w.word[0]!='c'&&w.word[0]!='d'&&w.word[0]!='e'&&w.word[0]!='f'){
			printf("单词首字母必须为小写字母a-f，请重新输入该单词。\n");
			i--;
			continue;
		}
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
	ToLowerCase(w.word); // 转换为小写字母
	if(w.word[0]!='a'&&w.word[0]!='b'&&w.word[0]!='c'&&w.word[0]!='d'&&w.word[0]!='e'&&w.word[0]!='f'){
			printf("单词首字母必须为小写字母a-f，请重新输入该单词。\n");
			return;
		}
	Node* check = L->head;
	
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
	printf("单词插入成功！\n");
}

//显示单词信息
void DisplayWords(SortList* L) {
	if (L == NULL) {
		printf("列表未初始化！\n");
		return;
	}
	Node* curr = L->head;
	for(int i = 0; i < L->length; i++) {
		printf("第%d个单词：", i+1);
		printf("%s", curr->data.word);
		printf(" %s. ", curr->data.partOfSpeech);
		printf("%s\n", curr->data.ChineseMeaning);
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
					printf("找到单词\n %s  ", curr->data.word);
					printf(" %s. ", curr->data.partOfSpeech);
					printf("%s\n", curr->data.ChineseMeaning);
				}
			}
			break;
		case 2:
			while (curr != NULL) {
				if (strcmp(curr->data.word, target) == 0) {
					printf("找到单词\n %s\n", curr->data.word);
					printf(" %s. ", curr->data.partOfSpeech);
					printf("%s\n", curr->data.ChineseMeaning);
				}
			}
			break;
		default:
			printf("无效选择！\n");
			FindWord(L, target); // 递归调用
			break;
	}
	printf("查找结束。\n");
	L->length++;
}

// 删除单词
void DeleteWord(SortList* L, const char* target) {
	if (L == NULL) {
		printf("列表未初始化！\n");
		return;
	}
	Node* curr = L->head;
	Node* prev = NULL;
	while(curr != NULL) {
		if (strcmp(curr->data.word, target) == 0) {
			if (prev == NULL) {
				L->head = curr->next; // 删除头节点
			} else {
				prev->next = curr->next; // 删除中间或尾节点
			}
			free(curr);
			L->length--;
			printf("单词 %s 删除成功！\n", target);
			return;
		}
		prev = curr;
		curr = curr->next;
	}
	printf("单词 %s 不存在，删除失败！\n", target);
}

void SaveToFile(SortList* L, const char* filename) {
	if (L == NULL) {
		printf("列表未初始化！\n");
		return;
	}
	FILE* file = fopen(filename, "w");
	if (file == NULL) {
		printf("无法打开文件 %s 进行写入！\n", filename);
		return;
	}
	Node* curr = L->head;
	while (curr != NULL) {
		fprintf(file, "%s %s. %s\n", curr->data.word, curr->data.partOfSpeech, curr->data.ChineseMeaning);
		curr = curr->next;
	}
	fclose(file);
	printf("单词已保存到文件 %s\n", filename);
}

SortList* LoadFromFile(const char* filename) {
	FILE* fp = fopen(filename, "r");
	if(fp == NULL){
		printf("无法打开文件 %s 进行读取！\n", filename);
		return NULL;
	}
	SortList* L = (SortList*)malloc(sizeof(SortList));
	ListInit(L);
	Word w;
	while (fscanf(fp, "%s %[^.]. %[^\n]", w.word, w.partOfSpeech, w.ChineseMeaning) == 3) {
		SortList templist;
		ListInit(&templist);
		InsertWord(&templist, w);
		printf("%s %s. %s\n", w.word, w.partOfSpeech, w.ChineseMeaning);
	}
	if(feof(fp)){
		printf("文件读取结束！\n");
	}else{
		printf("文件 %s 读取错误！\n", filename);
	}
	fclose(fp);
	return L;
}

void FreeList(SortList* L) {
	if (L == NULL) {
		return;
	}
	Node* curr = L->head;
	while (curr != NULL) {
		Node* temp = curr;
		curr = curr->next;
		free(temp);
	}
	free(L);
	printf("内存已释放！\n");
}

void ModifyWord(SortList* L, const char* target, Word newWord) {
	if(L == NULL) {
		printf("列表未初始化！\n");
		return;
	}
	Node* curr = L->head;
	while(curr != NULL) {
		if (strcmp(curr->data.word, target) == 0) {
			curr->data = newWord;
			printf("单词 %s 修改成功！\n", target);
			return;
		}
		curr = curr->next;
	}
	printf("单词 %s 不存在，修改失败！\n", target);
}

void ToLowerCase(char* str) {
	for (int i = 0; str[i]; i++) {
		if (str[i] >= 'A' && str[i] <= 'Z') {
			str[i] += ('a' - 'A');
		}
	}
}

