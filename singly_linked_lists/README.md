# C - Singly linked lists

A `list_t` node holds a string, its length, and a pointer to the next node. The last node has a null next pointer.

- `print_list` prints each node and returns the number printed.
- `list_len` counts the nodes.
- `add_node` inserts a node at the beginning.
- `add_node_end` appends a node to the end.
- `free_list` releases each node and its string. Set the caller's head pointer to `NULL` after freeing if it will be reused.

The two insertion functions copy their input strings. The caller retains ownership of the input and can change or release it independently of the list.
