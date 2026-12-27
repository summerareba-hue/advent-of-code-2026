// Library Imports
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Local Imports
#include "./heap.h"


NodeRef getNode(Heap* heap_ptr, int node_pos) {
    NodeRef node_ref;

    // Validate this this is a real array index
    if (node_pos < 0){
        printf("ERROR: %d is not a valid heap position. Must be positive.", node_pos);
        exit(EXIT_FAILURE);
    }
 
    // Validate that this relative position exists in the tree
    if (node_pos > heap_ptr->size) {
        printf("ERROR: %d is outside of the heap bounds (max size %d)", node_pos, heap_ptr->size);
    }

    // Node reference struct to differentiate from integer value itself
    node_ref.value = heap_ptr->data_ptr[node_pos];
    node_ref.pos = node_pos;

    // Get node value and return it.
    return node_ref;
}

int getRelativeNodePos(NodeRelationType type, int origin_pos) {
    // Return value, default to -1 to indicate error
    int relative_node_pos = -1;

    // Parent Node in a tree 
    if (type == PARENT) {
        relative_node_pos = floor(origin_pos/2);
    }

    // Left Node in a tree
    if (type == LEFT_CHILD){
        relative_node_pos = 2 * origin_pos;
    }

    // Right Node in a tree
    if (type == RIGHT_CHILD) {
        relative_node_pos = (2 * origin_pos) + 1;
    }

    // position of the node, related to original
    return relative_node_pos;
}

void print_heap(Heap* heap_ptr) {
    int data = *(heap_ptr->data_ptr);
    int size = heap_ptr->size;
    printf("%d first value %d is size\n", data, size);
}