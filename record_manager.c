#include "record_manager.h"

// Create a new node with the given record
Node* create_node(Record record) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        return NULL;
    }
    new_node->data = record;
    new_node->next = NULL;
    return new_node;
}

// Insert a record at the end of the linked list
void insert_record(Node** head, Record record) {
    Node* new_node = create_node(record);
    if (new_node == NULL) {
        return;
    }
    
    if (*head == NULL) {
        *head = new_node;
    } else {
        Node* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
    printf("Record added successfully!\n");
}

// Delete a record by ID
int delete_record(Node** head, int id) {
    if (*head == NULL) {
        printf("No records found.\n");
        return 0;
    }
    
    Node* current = *head;
    Node* prev = NULL;
    
    // Check if the first node is to be deleted
    if (current != NULL && current->data.id == id) {
        *head = current->next;
        free(current);
        printf("Record with ID %d deleted successfully!\n", id);
        return 1;
    }
    
    // Search for the node to delete
    while (current != NULL && current->data.id != id) {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {
        printf("Record with ID %d not found.\n", id);
        return 0;
    }
    
    prev->next = current->next;
    free(current);
    printf("Record with ID %d deleted successfully!\n", id);
    return 1;
}

// Update a record by ID
int update_record(Node* head, int id, Record new_record) {
    Node* current = head;
    
    while (current != NULL) {
        if (current->data.id == id) {
            new_record.id = id; // Preserve the original ID
            current->data = new_record;
            printf("Record with ID %d updated successfully!\n", id);
            return 1;
        }
        current = current->next;
    }
    
    printf("Record with ID %d not found.\n", id);
    return 0;
}

// Search for a record by ID
Node* search_record(Node* head, int id) {
    Node* current = head;
    
    while (current != NULL) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

// Search for records by name (returns first match)
Node* search_by_name(Node* head, const char* name) {
    Node* current = head;
    
    while (current != NULL) {
        if (strcmp(current->data.name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

// Display a single record
void display_record(Record record) {
    printf("\n=====================================\n");
    printf("ID:      %d\n", record.id);
    printf("Name:    %s\n", record.name);
    printf("Email:   %s\n", record.email);
    printf("Phone:   %s\n", record.phone);
    printf("Age:     %d\n", record.age);
    printf("=====================================\n");
}

// Display all records
void display_all_records(Node* head) {
    if (head == NULL) {
        printf("No records found.\n");
        return;
    }
    
    Node* current = head;
    int count = 0;
    
    printf("\n========== ALL RECORDS ==========\n");
    while (current != NULL) {
        display_record(current->data);
        current = current->next;
        count++;
    }
    printf("\nTotal records: %d\n", count);
}

// Free all nodes in the linked list
void free_list(Node** head) {
    Node* current = *head;
    Node* next;
    
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    
    *head = NULL;
}

// Save records to file
int save_to_file(Node* head, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Error: Cannot open file %s for writing\n", filename);
        return 0;
    }
    
    Node* current = head;
    int count = 0;
    
    while (current != NULL) {
        if (fwrite(&(current->data), sizeof(Record), 1, file) != 1) {
            fprintf(stderr, "Error: Failed to write record to file\n");
            fclose(file);
            return 0;
        }
        current = current->next;
        count++;
    }
    
    fclose(file);
    printf("Successfully saved %d record(s) to %s\n", count, filename);
    return 1;
}

// Load records from file
Node* load_from_file(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        // File doesn't exist yet, return empty list
        return NULL;
    }
    
    Node* head = NULL;
    Record record;
    int count = 0;
    
    while (fread(&record, sizeof(Record), 1, file) == 1) {
        insert_record(&head, record);
        count++;
    }
    
    fclose(file);
    if (count > 0) {
        printf("Successfully loaded %d record(s) from %s\n", count, filename);
    }
    
    return head;
}

// Get the next available ID
int get_next_id(Node* head) {
    int max_id = 0;
    Node* current = head;
    
    while (current != NULL) {
        if (current->data.id > max_id) {
            max_id = current->data.id;
        }
        current = current->next;
    }
    
    return max_id + 1;
}

// Clear input buffer
void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

