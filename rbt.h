#ifndef RBT_H
#define RBT_H

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define FAILURE -1

/* Type of the data stored in each node */
typedef int data_t;

/* Colour of a Red-Black Tree node */
typedef enum
{
    RED = 0,
    BLACK = 1
} color_t;

/* Tree node holding data, colour, child and parent links */
typedef struct node
{
    data_t data;
    color_t color;
    struct node *left;
    struct node *right;
    struct node *parent;
} tree_t;

/* Insert a new item into the tree and keep it balanced */
int insert(tree_t **root, data_t item);

/* Delete the given item from the tree and keep it balanced */
int delete(tree_t **root, data_t item);

/* Store the smallest value of the tree in min */
int find_minimum(tree_t **root, data_t *min);

/* Store the largest value of the tree in max */
int find_maximum(tree_t **root, data_t *max);

/* Delete the node holding the smallest value */
int delete_minimum(tree_t **root);

/* Delete the node holding the largest value */
int delete_maximum(tree_t **root);

/* Return the node containing item, or NULL if not found */
tree_t *search(tree_t *root, data_t item);

/* Display all the nodes of the tree */
void display(tree_t *root);

/* Print the details of a single node */
void print_node(tree_t *node);

/* Allocate and initialize a new node with the given item */
tree_t *create_node(data_t item);

/* Rotate the subtree at x to the left */
void left_rotate(tree_t **root, tree_t *x);

/* Rotate the subtree at y to the right */
void right_rotate(tree_t **root, tree_t *y);

/* Restore Red-Black properties after inserting node z */
void insert_fixup(tree_t **root, tree_t *z);

/* Restore Red-Black properties after a deletion, starting at x */
void delete_fixup(tree_t **root, tree_t *x, tree_t *x_parent);

/* Replace the subtree rooted at u with the subtree rooted at v */
void transplant(tree_t **root, tree_t *u, tree_t *v);

/* Return the leftmost (minimum) node of the subtree */
tree_t *tree_minimum(tree_t *node);

/* Return the rightmost (maximum) node of the subtree */
tree_t *tree_maximum(tree_t *node);

/* Free all the nodes of the tree */
void free_tree(tree_t *root);

#endif