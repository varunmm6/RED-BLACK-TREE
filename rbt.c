#include "rbt.h"

/* Allocate and initialize a new red node with the given item */
tree_t *create_node(data_t item)
{
    tree_t *new_node = malloc(sizeof(tree_t));
    if (new_node == NULL)
    {
        return NULL;
    }

    new_node->data = item;
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->parent = NULL;
    new_node->color = RED;

    return new_node;
}

/* Rotate the subtree at x to the left */
void left_rotate(tree_t **root, tree_t *x)
{
    tree_t *y = x->right;

    x->right = y->left;
    if (y->left != NULL)
    {
        y->left->parent = x;
    }

    y->parent = x->parent;
    if (x->parent == NULL)
    {
        *root = y;
    }
    else if (x == x->parent->left)
    {
        x->parent->left = y;
    }
    else
    {
        x->parent->right = y;
    }

    y->left = x;
    x->parent = y;
}

/* Rotate the subtree at y to the right */
void right_rotate(tree_t **root, tree_t *y)
{
    tree_t *x = y->left;

    y->left = x->right;
    if (x->right != NULL)
    {
        x->right->parent = y;
    }

    x->parent = y->parent;
    if (y->parent == NULL)
    {
        *root = x;
    }
    else if (y == y->parent->left)
    {
        y->parent->left = x;
    }
    else
    {
        y->parent->right = x;
    }

    x->right = y;
    y->parent = x;
}

/* Restore Red-Black properties after inserting node z */
void insert_fixup(tree_t **root, tree_t *z)
{
    tree_t *uncle;

    while (z->parent != NULL && z->parent->color == RED)
    {
        if (z->parent == z->parent->parent->left)
        {
            uncle = z->parent->parent->right;

            if (uncle != NULL && uncle->color == RED)
            {
                z->parent->color = BLACK;
                uncle->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->right)
                {
                    z = z->parent;
                    left_rotate(root, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                right_rotate(root, z->parent->parent);
            }
        }
        else
        {
            uncle = z->parent->parent->left;

            if (uncle != NULL && uncle->color == RED)
            {
                z->parent->color = BLACK;
                uncle->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->left)
                {
                    z = z->parent;
                    right_rotate(root, z);
                }
                
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                left_rotate(root, z->parent->parent);
            }
        }
    }
    (*root)->color = BLACK;
}

/* Insert a new item into the tree and keep it balanced */
int insert(tree_t **root, data_t item)
{
    tree_t *new_node = create_node(item);
    if (new_node == NULL)
    {
        return FAILURE;
    }

    tree_t *parent = NULL;
    tree_t *current = *root;

    while (current != NULL)
    {
        parent = current;
        if (item < current->data)
        {
            current = current->left;
        }
        else if (item > current->data)
        {
            current = current->right;
        }
        else
        {
            free(new_node);
            return FAILURE;
        }
    }

    new_node->parent = parent;

    if (parent == NULL)
    {
        *root = new_node;
    }
    else if (item < parent->data)
    {
        parent->left = new_node;
    }
    else
    {
        parent->right = new_node;
    }

    if (*root != new_node)
    {
        printf("\nBefore Balancing Red Black Tree is :\n");
        display(*root);
        printf("\n");
    }

    insert_fixup(root, new_node);
    return SUCCESS;
}

/* Return the node containing item, or NULL if not found */
tree_t *search(tree_t *root, data_t item)
{
    tree_t *current = root;
    while (current != NULL)
    {
        if (item == current->data)
        {
            return current;
        }
        else if (item < current->data)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }
    return NULL;
}

/* Return the leftmost (minimum) node of the subtree */
tree_t *tree_minimum(tree_t *node)
{
    if (node == NULL)
    {
        return NULL;
    }

    while (node->left != NULL)
    {
        node = node->left;
    }

    return node;
}

/* Return the rightmost (maximum) node of the subtree */
tree_t *tree_maximum(tree_t *node)
{
    if (node == NULL)
    {
        return NULL;
    }
    while (node->right != NULL)
    {
        node = node->right;
    }

    return node;
}

/* Store the smallest value of the tree in min */
int find_minimum(tree_t **root, data_t *min)
{
    if (*root == NULL)
    {
        return FAILURE;
    }

    tree_t *node = tree_minimum(*root);
    *min = node->data;

    return SUCCESS;
}

/* Store the largest value of the tree in max */
int find_maximum(tree_t **root, data_t *max)
{
    if (*root == NULL)
    {
        return FAILURE;
    }

    tree_t *node = tree_maximum(*root);
    *max = node->data;

    return SUCCESS;
}

/* Replace the subtree rooted at u with the subtree rooted at v */
void transplant(tree_t **root, tree_t *u, tree_t *v)
{
    if (u->parent == NULL)
    {
        *root = v;
    }
    else if (u == u->parent->left)
    {
        u->parent->left = v;
    }
    else
    {
        u->parent->right = v;
    }

    if (v != NULL)
    {
        v->parent = u->parent;
    }
}

/* Check whether a node is black (NULL nodes count as black) */
static int is_black(tree_t *node)
{
    return (node == NULL || node->color == BLACK);
}

/* Restore Red-Black properties after a deletion, starting at x */
void delete_fixup(tree_t **root, tree_t *x, tree_t *x_parent)
{
    tree_t *w;

    while (x != *root && is_black(x))
    {
        if (x == x_parent->left)
        {
            w = x_parent->right;

            if (w->color == RED)
            {
                w->color = BLACK;
                x_parent->color = RED;
                left_rotate(root, x_parent);
                w = x_parent->right;
            }

            if (is_black(w->left) && is_black(w->right))
            {
                w->color = RED;
                x = x_parent;
                x_parent = x->parent;
            }
            else
            {
                if (is_black(w->right)) 
                {
                    w->left->color = BLACK;
                    w->color = RED;
                    right_rotate(root, w);
                    w = x_parent->right;
                }

                w->color = x_parent->color;
                x_parent->color = BLACK;
                w->right->color = BLACK;
                left_rotate(root, x_parent);
                x = *root;
            }
        }
        else 
        {
            w = x_parent->left;

            if (w->color == RED)
            {
                w->color = BLACK;
                x_parent->color = RED;
                right_rotate(root, x_parent);
                w = x_parent->left;
            }

            if (is_black(w->left) && is_black(w->right))
            {
                w->color = RED;
                x = x_parent;
                x_parent = x->parent;
            }
            else
            {
                if (is_black(w->left))
                {
                    w->right->color = BLACK;
                    w->color = RED;
                    left_rotate(root, w);
                    w = x_parent->left;
                }

                w->color = x_parent->color;
                x_parent->color = BLACK;
                w->left->color = BLACK;
                right_rotate(root, x_parent);
                x = *root;
            }
        }
    }

    if (x != NULL)
    {
        x->color = BLACK;
    }
}

/* Delete the given item from the tree and keep it balanced */
int delete(tree_t **root, data_t item)
{
    tree_t *z = search(*root, item);
    if (z == NULL)
    {
        return FAILURE;
    }

    tree_t *y = z;
    tree_t *x;
    tree_t *x_parent;
    color_t y_orig_color = y->color;

    if (z->left == NULL)
    {
        x = z->right;
        x_parent = z->parent;
        transplant(root, z, z->right);
    }
    else if (z->right == NULL)
    {
        x = z->left;
        x_parent = z->parent;
        transplant(root, z, z->left);
    }
    else /* two children */
    {
        y = tree_minimum(z->right);
        printf("successor data : %d\n", y->data);
        y_orig_color = y->color;
        x = y->right;

        if (y->parent == z)
        {
            x_parent = y;
        }
        else
        {
            x_parent = y->parent;
            transplant(root, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }

        transplant(root, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    free(z);

    if (y_orig_color == BLACK)
    {
        delete_fixup(root, x, x_parent);
    }
    return SUCCESS;
}

/* Delete the node holding the smallest value */
int delete_minimum(tree_t **root)
{
    data_t min;

    if (find_minimum(root, &min) == FAILURE)
    {
        return FAILURE;
    }
    return delete(root, min);
}

/* Delete the node holding the largest value */
int delete_maximum(tree_t **root)
{
    data_t max;

    if (find_maximum(root, &max) == FAILURE)
    {
        return FAILURE;
    }
    return delete(root, max);
}
/* Display all the nodes of the tree in sorted (in-order) order */
void display(tree_t *root)
{
    if (root != NULL)
    {
        display(root->left);
        print_node(root);
        display(root->right);
    }
}
/* Print a node's data along with its colour */
void print_node(tree_t *node)
{
    const char *name;

    if (node->color == RED)
    {
        name = "RED";
    }
    else
    {
        name = "BLACK";
    }

    printf("(%d)--(%s->%d) ", node->data, name, node->color);
}
/* Free all the nodes of the tree */
void free_tree(tree_t *root)
{
    if (root == NULL)
    {
        return;
    }

    free_tree(root->left);
    free_tree(root->right);
    free(root);
}