// Yasmin Zubair
// Professor Chris Bowles
// COMP 322, Section 16676
// 2 December 2024
// Project 3 - File Allocation Table

#include <stdio.h>
#include <stdlib.h>

typedef struct block {
  int data;
  int next_index;
} block;

// Global Variables
block *table = NULL;
int head_index = -1;
int table_size;

// PRINT TABLE
void print_table() {
  printf("Array View:\n");
  printf("Index\tData\tNext\n");
  for (int i = 0; i < table_size; i++) {
    printf("%d\t\t%d\t\t%d\n", i, table[i].data, table[i].next_index);
  }

  printf("File View:\n");
  printf("Index\tData\tNext\n");
  int current_index = head_index;
  while (current_index != -1) {
    printf("%d\t\t%d\t\t%d\n", current_index, table[current_index].data,
           table[current_index].next_index);
    current_index = table[current_index].next_index;
  }
}

// ADD BLOCK
void add_block() {
  int new_index, new_data;
  printf("Enter an index for the block to add:\n");
  scanf("%d", &new_index);

  if (new_index < 0 || new_index >= table_size) {
    printf("Invalid index.\n");
    return;
  }

  printf("Enter an unsigned integer of data:\n");
  scanf("%d", &new_data);

  if (new_data < 0) {
    printf("Invalid data.\n");
    return;
  }

  if (head_index == -1) {
    head_index = new_index;
    table[new_index].data = new_data;
    printf("Added first block at index %d.\n", new_index);
  } else {
    int current_index = head_index;
    while (current_index != new_index) {
      if (table[current_index].next_index == -1) {
        table[current_index].next_index = new_index;
        table[new_index].data = new_data;
        printf("Added new block at index %d.\n", new_index);
        return;
      }
      current_index = table[current_index].next_index;
    }
    printf("Duplicate index detected.\n");
  }
}

// REMOVE BLOCK
void remove_block() {
  int removal_index;
  printf("Enter an index for the block to remove:\n");
  scanf("%d", &removal_index);

  if (removal_index < 0 || removal_index >= table_size) {
    printf("Invalid index.\n");
    return;
  }

  if (head_index == removal_index) {
    int replacement_index = table[removal_index].next_index;
    table[removal_index].data = 0;
    table[removal_index].next_index = -1;
    head_index = replacement_index;
    printf("Removed the block at head index %d.\n", removal_index);
  } else {
    int current_index = head_index;
    while (current_index != -1) {
      if (table[current_index].next_index == removal_index) {
        int replacement_index = table[removal_index].next_index;
        table[removal_index].data = 0;
        table[removal_index].next_index = -1;
        table[current_index].next_index = replacement_index;
        printf("Removed the block at index %d.\n", removal_index);
        return;
      }
      current_index = table[current_index].next_index;
    }
    printf("Unable to locate the block.\n");
  }
}

// MAIN
int main() {
  int option;

  printf("Enter the table size:\n");
  scanf("%d", &table_size);

  if (table_size <= 0) {
    printf("Invalid table size.\n");
    return 1;
  }

  table = malloc(sizeof(block) * table_size);
  if (table == NULL) {
    printf("Memory allocation failed.\n");
    return 1;
  }

  // Initialize the table
  for (int i = 0; i < table_size; i++) {
    table[i].data = 0;
    table[i].next_index = -1;
  }

  do {
    printf("\n1) Print the table\n");
    printf("2) Add a block to the table\n");
    printf("3) Remove a block from the table\n");
    printf("4) Quit the program\n");
    printf("Enter option:\n");
    scanf("%d", &option);

    switch (option) {
    case 1:
      print_table();
      break;
    case 2:
      add_block();
      break;
    case 3:
      remove_block();
      break;
    case 4:
      printf("Goodbye.\n");
      break;
    default:
      printf("Invalid option, try again.\n");
      break;
    }
  } while (option != 4);

  free(table);
  return 0;
}