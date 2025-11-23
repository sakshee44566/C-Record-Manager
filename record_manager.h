#ifndef RECORD_MANAGER_H
#define RECORD_MANAGER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_PHONE_LEN 20
#define FILENAME "records.dat"

// Record structure
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    char phone[MAX_PHONE_LEN];
    int age;
} Record;

// Linked list node structure
typedef struct Node {
    Record data;
    struct Node* next;
} Node;

// Function declarations
Node* create_node(Record record);
void insert_record(Node** head, Record record);
int delete_record(Node** head, int id);
int update_record(Node* head, int id, Record new_record);
Node* search_record(Node* head, int id);
Node* search_by_name(Node* head, const char* name);
void display_record(Record record);
void display_all_records(Node* head);
void free_list(Node** head);
int save_to_file(Node* head, const char* filename);
Node* load_from_file(const char* filename);
int get_next_id(Node* head);
void clear_input_buffer(void);

#endif // RECORD_MANAGER_H

