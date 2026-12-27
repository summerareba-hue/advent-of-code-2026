#ifndef AREBA_HEAP_H
#define AREBA_HEAP_H

// ENUM to specify node relation type
typedef enum {
    PARENT,
    LEFT_CHILD,
    RIGHT_CHILD
} NodeRelationType;

// Heap contains data array, and the 'heap-count' 
typedef struct {
    int* data_ptr;
    // Heap count is always <= len(arr)
    int count;
} Heap;

// NodeRef is for convience, not a ptr to actual heap elements
typedef struct {
    int value;
    int pos;
} NodeRef;

// Returns a NodeRef that contains the 
NodeRef getRelativeNode(Heap* heap_ptr, int node_pos);
// Returns int position of relative (left, right, parent)
int getRelativeNodePos(NodeRelationType type, int origin_pos);
// Returns tree height (log(n))
int getTreeHeight(Heap* heap_ptr);

// Display heap in ascii-tree structure
void print_heap(Heap* heap_ptr);
#endif