#define _CRT_SECURE_NO_WARNINGS 1
#include "DICTIONARY_H.h"

#define FILE_NAME "dictionary.txt"
void ListInit(SortList* L)
{
	if(L == NULL)
	{
		printf("链表初始化失败");
		return;
	}
	L->head = NULL;
	L->length = 0;
}

void ToLowerCase(char* str) {
	if (str == NULL) return;  // 防止空指针访问
	for (int i = 0; str[i] != '\0'; i++) {
		if (str[i] >= 'A' && str[i] <= 'Z') {
			str[i] += 32;  // ASCII码：大写转小写（差值32）
		}
	}
}

void SaveToFile(SortList* L, const char* filename) {
	if (L == NULL || filename == NULL) {
		printf("传入参数错误");
		return;
	}
	FILE* fp = fopen(filename, "w");
	if (fp == NULL) {
		printf("文件打开失败");
		return;
	}
	Node* current = L->head;
	while (current != NULL) {
		fprintf(fp, "%s %s %s\n", current->data.word, current->data.partOfSpeech, current->data.ChineseMeaning);	
		current = current->next;
	}
	fclose(fp);
	printf("单词已保存到文件 %s\n", filename);
}

void InputWords(SortList* L) {
	int n;
	printf("请输入要添加的单词数量: ");
	scanf("%d", &n);
	getchar(); // 清除缓冲区的换行符

	for(int i = 0; i < n; i++){
		Word w;
		printf("请输入第 %d 个单词的信息:\n", i + 1);
		printf("单词: ");
		fgets(w.word, sizeof(w.word), stdin);
		w.word[strcspn(w.word, "\n")] = '\0'; // 去除换行符
		ToLowerCase(w.word); // 转换为小写字母

		if(w.word[0] != 'a'&& w.word[0] != 'b'&& w.word[0] != 'c'&& w.word[0] != 'd'&& w.word[0] != 'e'&& w.word[0] != 'f'){
			printf("单词必须以字母a-f开头，请重新输入第 %d 个单词的信息:\n", i + 1);
			i--;
			continue;
		}
		printf("词性: ");
		fgets(w.partOfSpeech, sizeof(w.partOfSpeech), stdin);
		w.partOfSpeech[strcspn(w.partOfSpeech, "\n")] = '\0'; // 去除换行符
		printf("中文意思: ");
		fgets(w.ChineseMeaning, sizeof(w.ChineseMeaning), stdin);
		w.ChineseMeaning[strcspn(w.ChineseMeaning, "\n")] = '\0'; // 去除换行符

		// 将新单词插入到链表中
		InsertWordWithoutSave(L, w);
	}
	SaveToFile(L, FILE_NAME);
	printf("所有单词已成功添加并保存到文件\n");
}

void SortListByWord(SortList* L) {
	if (L == NULL || L->head == NULL || L->head->next == NULL) {
		printf("链表为空或只有一个节点，无需排序");
		return;
	}
	for(Node* i = L->head; i != NULL; i = i->next) {
		for(Node* j = i->next; j != NULL; j = j->next) {
			if(strcmp(i->data.word, j->data.word) > 0) {
				Word temp = i->data;
				i->data = j->data;
				j->data = temp;
			}
		}
	}
	printf("单词已按字母顺序排序");
	SaveToFile(L, FILE_NAME);
}

void InsertWord(SortList* L, Word w){
	if(L==NULL){
		printf("链表未初始化\n");
		return;
	}
	ToLowerCase(w.word); 
	if(w.word[0] != 'a'&& w.word[0] != 'b'&& w.word[0] != 'c'&& w.word[0] != 'd'&& w.word[0] != 'e'&& w.word[0] != 'f'){
		printf("单词必须以字母a-f开头，插入失败\n");
		return;
	}
	Node* check = L->head;
	while(check != NULL){
		if(strcmp(check->data.word, w.word) == 0){
			printf("单词已存在，插入失败\n");
			return;
		}
		check = check->next;
	}
	Node* newNode = (Node*)malloc(sizeof(Node));
	if(newNode == NULL){
		printf("内存分配失败，插入失败\n");
		return;
	}
	newNode->data = w;

	Node* prev = NULL;
	Node* curr = L->head;
	while(curr != NULL && strcmp(curr->data.word, w.word) < 0){
		prev = curr;
		curr = curr->next;
	}
	
	if(prev == NULL){
		newNode->next = L->head;
		L->head = newNode;
	}
	else{
		prev->next = newNode;
		newNode->next = curr;
	}
	L->length++;
	SaveToFile(L, FILE_NAME);
	printf("单词 %s 已成功插入并保存\n", w.word);
}

void DisplayWords(SortList* L) {
	if (L == NULL || L->head == NULL) {
		printf("链表为空，无单词可显示\n");
		return;
	}
	printf("当前单词列表:\n");
	Node* current = L->head;
	while (current != NULL) {
		printf("%s %s. %s\n", current->data.word, current->data.partOfSpeech, current->data.ChineseMeaning);
		current = current->next;
	}
}

void FindWord(SortList* L, const char* target) {
	if (L == NULL || L->head == NULL) {
		printf("链表为空，无单词可查找\n");
		return;
	}
	char lowerTarget[50];
	strcpy(lowerTarget, target);
	ToLowerCase(lowerTarget); // 转换为小写字母
	int choice;
	printf("请选择查找方式:\n1. 精确查找\n2. 模糊查找\n请输入选项(1或2): ");
	scanf("%d", &choice);
	getchar(); // 清除缓冲区的换行符
	Node* curr = L->head;
	int found = 0;
	switch (choice)
	{
	case 1:
		while(curr!= NULL){
			if(strcmp(curr->data.word, lowerTarget) == 0){
				printf("找到单词: %s %s. %s\n", curr->data.word, curr->data.partOfSpeech, curr->data.ChineseMeaning);
				found = 1;
				break;
			}
			curr = curr->next;
		}
		break;
	case 2:
		while(curr!= NULL){
			if(strstr(curr->data.word, lowerTarget) != NULL){
				printf("找到单词: %s %s. %s\n", curr->data.word, curr->data.partOfSpeech, curr->data.ChineseMeaning);
				found = 1;
			}
			curr = curr->next;
		}
		break;
	
	default:
		printf("无效选项，请重新输入\n");
		break;
	}
	if(!found){
		printf("未找到单词 %s\n", target);
	}

}

void DeleteWord(SortList* L, const char* target) {
	if(L == NULL || L->head == NULL){
		printf("链表为空，无单词可删除\n");
		return;
	}
	char lowerTarget[50];
	strcpy(lowerTarget, target);
	ToLowerCase(lowerTarget);
	Node* curr = L->head;
	Node* prev = NULL;
	while(curr != NULL){
		if(strcmp(curr->data.word, lowerTarget) == 0){//strcmp比较字符串是否相等,返回0表示相等

			if(prev == NULL){// 删除头节点
				L->head = curr->next;
			}
			else{
				prev->next = curr->next;
			}
			free(curr);
			L->length--;
			SaveToFile(L, FILE_NAME);
			printf("单词 %s 已成功删除，并且保存到文件\n", target);
			return;
		}
		prev = curr;
		curr = curr->next;
	}
	if(curr == NULL){
		printf("未找到单词 %s\n", target);
	}
}

SortList* LoadFromFile(const char* filename) {
	FILE* fp = fopen(filename, "r");
	if (fp == NULL) {
		return NULL;
	}
	SortList* L = (SortList*)malloc(sizeof(SortList));
	if (L == NULL) {
		printf("内存分配失败，无法加载单词\n");
		fclose(fp);
		return NULL;
	}
	ListInit(L);
	char line[200];
	while(fgets(line, sizeof(line), fp) != NULL){
		line[strcspn(line, "\n")] = '\0'; // 去除换行符
		if(strlen(line) == 0){
			continue;
		}
		Word w;
		char* p = line;
		int word_Len = strcspn(p, " \t");
		if(word_Len > 0){
			strncpy(w.word, p, word_Len);
			w.word[word_Len] = '\0';
			p += word_Len;
		}

		p += strspn(p, " \t");
		int pos_Len = strcspn(p, " \t");
		if(pos_Len > 0){
			strncpy(w.partOfSpeech, p, pos_Len);
			w.partOfSpeech[pos_Len] = '\0';
			p += pos_Len;
		}

		p += strspn(p, " \t");
		int ChineseMeaning_Len = strcspn(p, "\n");
		if(ChineseMeaning_Len > 0){
			strncpy(w.ChineseMeaning, p, ChineseMeaning_Len);
			w.ChineseMeaning[ChineseMeaning_Len] = '\0';
			p += ChineseMeaning_Len;
		}

		if(strlen(w.word) > 0){
			InsertWordSilent(L, w);

		}
		else{
			printf("文件格式错误，跳过一行\n");
		}
	}

	fclose(fp);
	printf("单词已从文件 %s 加载\n", filename);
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
	printf("链表内存已释放\n");
}


void ModifyWord(SortList* L, const char* target, Word newWord) {
	if(L == NULL || L->head == NULL){
		printf("链表为空，无单词可修改\n");
		return;
	}

	Node* check = L->head;
	char lowerTarget[50];
	strcpy(lowerTarget, target);
	ToLowerCase(lowerTarget);
	while(check != NULL){
		if(strcmp(check->data.word, lowerTarget) == 0){
			printf("找到单词: %s %s. %s\n", check->data.word, check->data.partOfSpeech, check->data.ChineseMeaning);
			strcpy(check->data.partOfSpeech, newWord.partOfSpeech);
			strcpy(check->data.ChineseMeaning, newWord.ChineseMeaning);
			printf("单词 %s 已成功修改为: %s %s. %s, 新的中文释义为: %s\n", target, check->data.word, check->data.partOfSpeech, check->data.ChineseMeaning, newWord.ChineseMeaning);
			SaveToFile(L, FILE_NAME);
			break;
		}
		check = check->next;
	}
	if(check == NULL){
		printf("未找到单词 %s\n", target);
	}
}


void SelectWordsSaveToFile(SortList* L, const char* filename){
	FILE* fp = fopen(filename, "w");
	if(fp == NULL){
		printf("文件打开失败，无法保存单词\n");
		return;
	}

	Node* curr = L->head;
	while(curr != NULL){
		if(curr->data.word[0] == 'a' || curr->data.word[0] == 'c' || curr->data.word[0] == 'e' || curr->data.word[0] == 'f'){
			fprintf(fp, "%s %s %s\n", curr->data.word, curr->data.partOfSpeech, curr->data.ChineseMeaning);
		}
		curr = curr->next;
	}
	printf("首字母为a c e f的单词已保存到文件 %s\n", filename);
	fclose(fp);
}

void InsertWordWithoutSave(SortList* L, Word w){
	if(L == NULL){
		printf("链表为空，无法插入单词\n");
		return;
	}
	ToLowerCase(w.word);
	if(w.word[0] != 'a'&& w.word[0] != 'b'&& w.word[0] != 'c'&& w.word[0] != 'd'&& w.word[0] != 'e'&& w.word[0] != 'f'){
		printf("单词必须以字母a-f开头，插入失败\n");
		return;
	}
	Node* check = L->head;
	while(check != NULL){
		if(strcmp(check->data.word, w.word) == 0){
			printf("单词已存在，插入失败\n");
			return;
		}
		check = check->next;
	}

	Node* newNode = (Node*)malloc(sizeof(Node));
	if(newNode == NULL){
		printf("内存分配失败，插入失败\n");
		return;
	}
	newNode->data = w;

	Node* curr = L->head;
	Node* prev = NULL;
	while(curr != NULL && strcmp(curr->data.word, w.word) < 0){
		prev = curr;
		curr = curr->next;
	}

	if(prev == NULL){
		newNode->next = L->head;
		L->head = newNode;
	}
	else{
		prev->next = newNode;
		newNode->next = curr;
	}
	L->length++;
	printf("单词 %s 已成功插入链表\n", w.word);
}

void InsertWordSilent(SortList* L, Word w) {
	if(L == NULL){
		printf("链表为空，无法插入单词\n");
		return;
	}
	ToLowerCase(w.word);
	if(w.word[0] != 'a'&& w.word[0] != 'b'&& w.word[0] != 'c'&& w.word[0] != 'd'&& w.word[0] != 'e'&& w.word[0] != 'f'){
		printf("单词必须以字母a-f开头，插入失败\n");
		return;
	}
	Node* check = L->head;
	while(check != NULL){
		if(strcmp(check->data.word, w.word) == 0){
			return;
		}
		check = check->next;
	}

	Node* newNode = (Node*)malloc(sizeof(Node));

	if(newNode == NULL){
		printf("内存分配失败，插入失败\n");
		return;
	}

	newNode->data = w;

	Node* curr = L->head;
	Node* prev = NULL;
	while(curr != NULL && strcmp(curr->data.word, w.word) < 0){
		prev = curr;
		curr = curr->next;
	}
	if(prev == NULL){
		newNode->next = L->head;
		L->head = newNode;
	}
	else{
		prev->next = newNode;
		newNode->next = curr;
	}
	L->length++;
	
}

void menu(void){
	printf("===== 英语词典管理系统 =====\n");
	printf("1. 输入多个单词\n");
	printf("2. 显示所有单词\n");
	printf("3. 查找单词\n");
	printf("4. 插入单词\n");
	printf("5. 删除单词\n");
	printf("6. 修改单词\n");
	printf("7. 选择首字母为a c e f的单词并保存到文件\n");
	printf("8. 退出系统\n");
	printf("=========================\n");
}
