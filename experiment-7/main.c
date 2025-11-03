#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DICTIONARY_H.h"

#define FILE_NAME "dictionary.txt"

int main()
{
    SortList* dictionary = NULL;
    int choice = 0;
    char target[50];
    char filename[50];
    Word newWord;

    printf("加载词典中...\n");
    dictionary = LoadFromFile(FILE_NAME);
    if(dictionary == NULL){
        dictionary = (SortList*)malloc(sizeof(SortList));
        if(dictionary == NULL){
            printf("内存分配失败！\n");
            return -1;
        }
        ListInit(dictionary);
        printf("未找我词典文件，新建空词典！\n");
    }else{
        printf("词典加载成功！共有%d个单词。\n", dictionary->length);
    }
    printf("欢迎使用简易词典管理系统！\n");

}

