#include "record_manager.h"

void print_menu(void) {
    printf("\n========== RECORD MANAGER ==========\n");
    printf("1. Add Record\n");
    printf("2. Delete Record\n");
    printf("3. Update Record\n");
    printf("4. Search Record by ID\n");
    printf("5. Search Record by Name\n");
    printf("6. Display All Records\n");
    printf("7. Save Records to File\n");
    printf("8. Load Records from File\n");
    printf("9. Exit\n");
    printf("====================================\n");
    printf("Enter your choice: ");
}

Record get_record_input(Node* head) {
    Record record;
    
    record.id = get_next_id(head);
    printf("Auto-assigned ID: %d\n", record.id);
    
    printf("Enter name: ");
    if (fgets(record.name, MAX_NAME_LEN, stdin) != NULL) {
        // Remove newline character
        size_t len = strlen(record.name);
        if (len > 0 && record.name[len - 1] == '\n') {
            record.name[len - 1] = '\0';
        }
    }
    
    printf("Enter email: ");
    if (fgets(record.email, MAX_EMAIL_LEN, stdin) != NULL) {
        size_t len = strlen(record.email);
        if (len > 0 && record.email[len - 1] == '\n') {
            record.email[len - 1] = '\0';
        }
    }
    
    printf("Enter phone: ");
    if (fgets(record.phone, MAX_PHONE_LEN, stdin) != NULL) {
        size_t len = strlen(record.phone);
        if (len > 0 && record.phone[len - 1] == '\n') {
            record.phone[len - 1] = '\0';
        }
    }
    
    printf("Enter age: ");
    if (scanf("%d", &record.age) != 1) {
        record.age = 0;
    }
    clear_input_buffer();
    
    return record;
}

int main(void) {
    Node* head = NULL;
    int choice;
    int id;
    char name[MAX_NAME_LEN];
    Record record;
    Node* found;
    
    // Try to load existing records
    head = load_from_file(FILENAME);
    
    while (1) {
        print_menu();
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();
        
        switch (choice) {
            case 1: // Add Record
                record = get_record_input(head);
                insert_record(&head, record);
                break;
                
            case 2: // Delete Record
                printf("Enter ID to delete: ");
                if (scanf("%d", &id) == 1) {
                    delete_record(&head, id);
                } else {
                    printf("Invalid ID.\n");
                    clear_input_buffer();
                }
                clear_input_buffer();
                break;
                
            case 3: // Update Record
                printf("Enter ID to update: ");
                if (scanf("%d", &id) == 1) {
                    clear_input_buffer();
                    printf("Enter new record details:\n");
                    record = get_record_input(head);
                    record.id = id; // Preserve the ID
                    update_record(head, id, record);
                } else {
                    printf("Invalid ID.\n");
                    clear_input_buffer();
                }
                break;
                
            case 4: // Search by ID
                printf("Enter ID to search: ");
                if (scanf("%d", &id) == 1) {
                    found = search_record(head, id);
                    if (found != NULL) {
                        display_record(found->data);
                    } else {
                        printf("Record with ID %d not found.\n", id);
                    }
                } else {
                    printf("Invalid ID.\n");
                    clear_input_buffer();
                }
                clear_input_buffer();
                break;
                
            case 5: // Search by Name
                printf("Enter name to search: ");
                if (fgets(name, MAX_NAME_LEN, stdin) != NULL) {
                    size_t len = strlen(name);
                    if (len > 0 && name[len - 1] == '\n') {
                        name[len - 1] = '\0';
                    }
                    found = search_by_name(head, name);
                    if (found != NULL) {
                        display_record(found->data);
                    } else {
                        printf("Record with name '%s' not found.\n", name);
                    }
                }
                break;
                
            case 6: // Display All Records
                display_all_records(head);
                break;
                
            case 7: // Save to File
                if (save_to_file(head, FILENAME)) {
                    printf("Records saved successfully!\n");
                } else {
                    printf("Failed to save records.\n");
                }
                break;
                
            case 8: // Load from File
                free_list(&head);
                head = load_from_file(FILENAME);
                if (head == NULL) {
                    printf("No records loaded. File may be empty or not exist.\n");
                }
                break;
                
            case 9: // Exit
                printf("Saving records before exit...\n");
                save_to_file(head, FILENAME);
                free_list(&head);
                printf("Thank you for using Record Manager!\n");
                return 0;
                
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    
    return 0;
}

