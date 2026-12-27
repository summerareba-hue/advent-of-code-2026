// Library Imports
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Local Imports
#include "./heap.h"

NodeRef getNodeRef(Heap* heap_ptr, int node_pos) {
    NodeRef node_ref;

    // Validate this this is a real array index
    if (node_pos < 0){
        printf("ERROR: %d is not a valid heap position. Must be positive.", node_pos);
        exit(EXIT_FAILURE);
    }
 
    // Validate that this relative position exists in the tree
    if (node_pos > heap_ptr->count) {
        printf("ERROR: %d is outside of the heap bounds (max count %d)", node_pos, heap_ptr->count);
    }

    // Node position conversion from 1-based to 0-based
    int arr_indx = node_pos - 1;

    // Node reference struct to differentiate from integer value itself
    node_ref.value = heap_ptr->data_ptr[arr_indx];
    node_ref.pos = node_pos;

    // Get node value and return it.
    return node_ref;
}

int getRelativeNodePos(NodeRelationType type, int origin_pos) {
    // Return value, default to -1 to indicate error
    int relative_node_pos = -1;

    // Parent Node in a tree 
    if (type == PARENT) {
        relative_node_pos = origin_pos/2;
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

int getTreeHeight(Heap* heap_ptr) {
    // Array position of final leaf node
    int end = heap_ptr->count;
    // Track current arr position, starting at the end
    int curr = end;
    // Count number of edges/jumps
    int jumps = 0;

    // Loop until current position is top node (position 0)
    while (curr > 1) {
        int prev = curr;
        curr = getRelativeNodePos(PARENT, curr);
        jumps++;
    }

    // Height of tree is equal to number of edges
    int height = jumps;
    return height;
}

void print_heap(Heap* heap_ptr) {

    puts("PRINTING TREE:\n");

    // constants - node positions
    const int max_pos = heap_ptr->count;
    const int num_levels = getTreeHeight(heap_ptr);

    // constants - formatting
    const char* node_fmt = " <%d> ";
    const int fmt_len = strlen(node_fmt);
    const int max_width = fmt_len * pow(2, num_levels);

    // Print in level order, formatted
    for (int level = 0; level <= num_levels; level++) {
        
        // Calculate arr positions of first/last nodes
        int start = pow(2, level);
        int end = fmin(max_pos, pow(2, level + 1) - 1);

        // Calculate formatting / padding of this level
        int num_nodes = pow(2, level);
        int level_width = num_nodes * fmt_len;
        int left_padding = ((max_width - level_width)/2)/2;

        // Print Padding
        for(int i=0; i<=left_padding; i++){
            printf("  ");
        } 
        // Print Nodes on this level
        for (int pos = start; pos <= end; pos++) {
            NodeRef node = getNodeRef(heap_ptr, pos);
            printf(node_fmt, node.value);
        }
        // Print break for next level
        puts("\n");
    }
}

