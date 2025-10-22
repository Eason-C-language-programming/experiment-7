#ifndef DICTIONARY_H
#define DICTIONARY_H

typedef struct DictionaryNode {
	char* word;
	char* definition;
	struct DictionaryNode* next;
} DictionaryNode;

#endif // !DICTIONARY_H
