#include <stdio.h>
#include <stdlib.h>

typedef struct listnode {
	int value;
	struct listnode * next;
	} * List;

int is_empty(List list) {
	return list == NULL;
}

void insert(List * list, int value) {		// Inserts a node at the start of a list
	List current_head = *list;
	List new_head = malloc(sizeof(struct listnode));
	new_head->value = value;
	new_head->next = current_head;
	*list = new_head;
}

void insert_at_end(List * list, int value) {
	while (*list != NULL) {
		list = &((*list)->next);
	}
	*list = malloc(sizeof(struct listnode));
	(*list)->value = value;
	(*list)->next = NULL;
}

void print(List list) {
	printf("list: ");
	while(list) {
		printf(" -> %d", list->value);
		list = list->next;
	}
	printf(" -> NULL\n");
}

int length(List list) {
	int counter = 0;
	while(list) {
		counter++;
		list = list->next;
	}
	return counter;
}

List find(List list, int value) {		// Finds a node in a list and returns the list from
	while(list && list->value != value) {	// this node onwards - returns NULL if node isn't there
		list = list->next;
	}
	return list;
}

void delete(List * list, int value) {
	List temp;
	while(*list && (*list)->value != value) {
		list = &((*list)->next);
	}
	if (*list) {
		temp = *list;
		*list = temp->next;
		free(temp);
	}
}

void reverse(List * list) {
	List prev = NULL, curr = *list, next = NULL;
	while (curr != NULL) {
		next = curr->next;
		curr->next = prev;
		prev = curr;
		curr = next;
	}
	*list = prev;
}

void reverse_rec(List * list) {
	List first, rest;
	if (*list == NULL || (*list)->next == NULL)
		return;
	first = *list;
	rest  = (*list)->next;
	reverse_rec(&((*list)->next));
	rest->next = first;
	*list = first->next;
	first->next = NULL;
}

void free_list(List list) {
	List rest;
	while (list != NULL)  {
		rest = list->next;
		free(list);
		list = rest;
	}
}

int main(int argc, char **argv) {
	int val, selection;
	List list = NULL;
	while (--argc) {
		argv++;
		insert(&list, atoi(*argv));
	}
	do {
		printf("\n");
		printf(" 1. Print list\n");
		printf(" 2. Check if list is empty\n");
		printf(" 3. Count the nodes of the list\n");
		printf(" 4. Insert a node at the start of the list\n");
		printf(" 5. Insert a node at the end of the list\n");
		printf(" 6. Delete a node from the list\n");
		printf(" 7. Reverse the list\n");
		printf(" 8. Reverse the list (recursively)\n");
		printf(" 9. Free the list\n");
		printf(" 0. Exit\n");
		printf("\n Your selection: ");
		scanf("%d", &selection);
		printf("\n");
		switch (selection) {
			case 1:
				print(list);
 				break;
			case 2:
				if (is_empty(list)) {
					printf("Yes, it is\n");
				}
				else {
					printf("No, it isn't\n");
				}
				break;
			case 3:
				printf("List contains %d nodes\n", length(list));
				break;
			case 4:
				printf("Give node value: ");
				scanf("%d", &val);
				insert(&list, val);
				print(list);
				break;
			case 5:
				printf("Give node value: ");
				scanf("%d", &val);
				insert_at_end(&list, val);
				print(list);
				break;
			case 6:
				printf("Give node value: ");
				scanf("%d", &val);
				delete(&list, val);
				print(list);
				break;
			case 7:
				reverse(&list);
				print(list);
				break;
			case 8:
				reverse_rec(&list);
				print(list);
				break;
			case 9:
				free_list(list);
				list = NULL;
				break;
		}
	} while (selection != 0);
	return 0;
}
