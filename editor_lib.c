#include "editor_lib.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Functions about ll_text...
// append a line: add to the end of the linked list
ll_text *append_text(ll_text *list, char *text) {
  ll_text *new_node = calloc(1, sizeof(ll_text));
  ll_text *current = list;
  if (!list) {
    new_node->text = strdup(text);
    new_node->next = NULL;
    return new_node;
  }
  while (1) {
    if (current->next == NULL) {
      new_node->text = strdup(text);
      new_node->next = NULL;
      current->next = new_node;
      return list;
    }
    current = current->next;
  }
  return list;
}

void save_to_file(ll_text *list, const char *filename) {
  FILE *outfile = fopen(filename, "w");
  for (ll_text *here = list; here; here = here->next) {
    fprintf(outfile, "%s\n", here->text);
  }
  fclose(outfile);
}

int ll_text_length(ll_text *list) {
  ll_text *current = list;
  if (!list) {
    return 0;
  }
  int count = 0;
  while (current->next != NULL) {
    count++;
    current = current->next;
  }
  count++;
  return count;
}

// insert a specific line: add to specific place in the linked list; this is the
// new entry at the specified line
ll_text *insert_text(ll_text *list, char *text, int position) {
  ll_text *new_node = calloc(1, sizeof(ll_text));
  ll_text *current = list;
  new_node->text = strdup(text);

  if (position == 0) {
    new_node->next = list;
    return new_node;
  }

  int count = 0;
  while (1) {
    if (count + 1 == position) {
      new_node->next = current->next;
      current->next = new_node;
      return list;
    }
    current = current->next;
    count++;
  }
  return list;
}

// delete a specific line: delete the ith entry in the linked list and return
// the new front of the linked list.
ll_text *delete_text(ll_text *list, int position) {
  ll_text *current = list;
  if (!list) {
    return NULL;
  }

  if (position == 0) {
    ll_text *temp = current;
    list = current->next;
    free(temp->text);
    free(temp);
    return list;
  }

  int count = 0;
  while (1) {
    if (count + 1 == position) {
      ll_text *temp = current->next;
      current->next = current->next->next;
      free(temp->text);
      free(temp);
      return list;
    }
    current = current->next;
    count++;
  }
  return list;
}

// replace a line: go to the specific entry, free the text that's there, replace
// it with a copy of the specified text.
ll_text *replace_text(ll_text *list, char *text, int position) {
  if (!list) {
    return NULL;
  }

  ll_text *current = list;
  if (position == 0) {
    free(current->text);
    current->text = strdup(text);
    return list;
  }

  int count = 0;
  while (current != NULL) {
    if (count == position) {
      free(current->text);
      current->text = strdup(text);
      return list;
    }
    current = current->next;
    count++;
  }
  return list;
}

// duplicate a list. Returns a copy of the list, including newly copied versions
// of all of the strings.
ll_text *duplicate_ll_text(ll_text *list) {
  if (list == NULL) {
    return NULL;
  }
  ll_text *copy = calloc(1, sizeof(ll_text));
  ll_text *current = list;
  ll_text *current2 = copy;

  current2->text = strdup(current->text);
  current = current->next;
  while (current != NULL) {
    current2->next = calloc(1, sizeof(ll_text));
    current2 = current2->next;
    current2->text = strdup(current->text);
    current = current->next;
  }
  return copy;
}

// functions about the state stack...
ll_text_stack *load_from_file(const char *filename) {
  ll_text *lines = NULL;
  ll_text_stack *stack = calloc(1, sizeof(ll_text_stack));
  char buf[1024];
  FILE *infile = fopen(filename, "r");
  while (fgets(buf, 1024, infile)) {
    chomp(buf);
    lines = append_text(lines, buf);
  }
  stack->lines = lines;
  fclose(infile);
  return stack;
}

ll_text_stack *new_stack_empty_text(void) {
  ll_text_stack *stack = calloc(1, sizeof(ll_text_stack));
  stack->lines = NULL;
  return stack;
}

// Push a new state onto the stack that's an exact copy of the state currently
// at the top.
ll_text_stack *push_duplicate(ll_text_stack *stack) {
  ll_text_stack *dupe = calloc(1, sizeof(ll_text_stack));
  ll_text_stack *top = stack;
  dupe->lines = duplicate_ll_text(stack->lines);
  dupe->next = top;
  return dupe;
}

// Push a new entry onto the stack that has an empty ll_text at the top.
ll_text_stack *push_empty(ll_text_stack *stack) {
  ll_text_stack *empty = calloc(1, sizeof(ll_text_stack));
  ll_text_stack *top = stack;
  empty->lines = NULL;
  empty->next = top;
  return empty;
}

// undo, removing the most recent state
// this has to free all the memory associated with that state
ll_text_stack *pop_stack(ll_text_stack *stack) {
  if (stack == NULL) {
    return NULL;
  }
  ll_text_stack *top = stack;
  ll_text_stack *nextTop = stack->next;
  ll_text *current = top->lines;
  while (current != NULL) {
    ll_text *temp = current;
    current = current->next;
    free(temp->text);
    free(temp);
  }
  free(top);
  return nextTop;
}

// Find the first newline in the input and replace it with \0
void chomp(char *s) {
  for (int i = 0; s[i]; i++) {
    if (s[i] == '\n' || s[i] == '\r') {
      // Check for \r in case we're on Windows or a very old Mac??
      // Look, I won't stop you from doing CSE 13s on a Mac from 2001 or prior.
      s[i] = '\0';
      break;
    }
  }
}
