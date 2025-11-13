# Homework 4: Design Document

  * author: *David Han*
  * date: October 31 2024

## introduction

In this homework, I will be building a text editor.

TODO(you): write code for each of the nine functions.

## function 1: ll_text *append_text(ll_text *list, char *text)

For this function, I will have to use malloc or calloc to allocate a space equal to the size of ll_text to be set as the new node to append. The new node will then be set to the text given as the input by strdup and next will be set to NULL. If the list is empty the function will return the new node as the front but if it is not, it will return the pointer to the list as the front. Then the previous last node will have its next set to the address of the new node.

## function 2: ll_text *insert_text(ll_text *list, char *text, int position)

For this function, I can find reuse the code from append to allocate a space for the text and strdup it. I can then have a for loop iterate through the linked list until it reaches the position of the text to be edited. The new node will be inserted at this location and it will point to the next pointer in the linked list. The next of the previous pointer would also have to be changed to the current pointer's address.

## function 3: ll_text *delete_text(ll_text *list, int position)

For this function, I can use a for loop to iterate to the position to be deleted. The previous node would have its next set to the pointer after the current node being deleted. Then I would delete the node by freeing the allocated space there. 

## function 4: ll_text *replace_text(ll_text *list, char *text, int position)

For this function, I would likely reuse my code from the insert_text function and instead replace the text at the location with the new text and not change any of the next pointers.

## function 5: ll_text *duplicate_ll_text(ll_text *list)
For this function I would use a while loop to iterate through the linked list and add a count for every node iterated through until the next pointer is equal to NULL. I would then calloc a new space for each node, strdup the text and the next at each node and add them to the duplicated ll_text. I would output the pointer to the new list.

## function 6: int ll_text_length(ll_text *list)

For this function, I can make a while loop add a count for each node traversed until it reaches NULL for next. It will then return the count. If the list is empty or NULL it will return 0.

## function 7: ll_text_stack *push_duplicate(ll_text_stack *stack)

For this function I can calloc a new stack entry set to the copy of ll_text using duplicate_ll_text function. I will then return the new stack entry because the last entry to a stack is the first one out and it would be the top of the stack. 

## function 8: ll_text_stack *push_empty(ll_text_stack *stack)

For this function I can calloc a new stack entry and it will already be set to null. I will then return this new stack entry.

## function 9: ll_text_stack *pop_stack(ll_text_stack *stack)

For this function I can use free on the current top of the stack. I will then return a pointer to the new top of the stack. If the stack is empty, I will return NULL. 