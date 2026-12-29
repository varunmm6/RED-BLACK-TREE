# Red Black Tree

A menu-driven implementation of a Red Black Tree (a self-balancing binary search tree) in C.

## Features

- Insert elements (duplicates are rejected)
- Search for an element
- Delete an element
- Find and delete the minimum or maximum element
- Display the tree in sorted order with node colours

## Red Black Tree properties

1. Every node is either red or black.
2. The root is black.
3. NULL leaves are considered black.
4. A red node cannot have a red child.
5. Every path from a node to its NULL leaves has the same number of black nodes.

These rules keep the height at O(log n), so search, insertion and deletion take O(log n) time.

## How it works

Each node stores its data, its colour and links to its left child, right child and parent. Smaller values go to the left and larger values go to the right.

### Rotations

A rotation moves a child up and its parent down while keeping the values in sorted order. Left and right rotations are used to rebalance the tree.

### Insertion

The new element is placed as in a binary search tree and coloured red. If its parent is also red, the tree is fixed based on the colour of the uncle (the parent's sibling):

| Case | Fix |
|------|-----|
| Uncle is red | Recolour parent and uncle black and grandparent red, then continue from the grandparent |
| Uncle is black, node is an inner child | Rotate at the parent, which turns it into the outer case |
| Uncle is black, node is an outer child | Recolour parent and grandparent, then rotate at the grandparent |

The root is always coloured black at the end.

### Deletion

- A node with at most one child is replaced by that child.
- A node with two children is replaced by its inorder successor (the smallest value in its right subtree).

If the node removed or moved was originally black, some paths are left one black node short. This is fixed based on the sibling:

| Case | Fix |
|------|-----|
| Sibling is red | Recolour and rotate at the parent to get a black sibling |
| Sibling is black with two black children | Colour the sibling red and move the problem up to the parent |
| Sibling is black and only its near child is red | Rotate at the sibling, which leads to the next case |
| Sibling is black and its far child is red | Recolour and rotate at the parent, and the tree is balanced |

### Search, minimum and maximum

Search compares the value with each node and moves left or right. The minimum is the leftmost node and the maximum is the rightmost node.

### Display

An inorder traversal (left, node, right) prints the elements in ascending order. Each is shown with its colour name and code (RED = 0, BLACK = 1).

## Menu options

| Choice | Operation |
|--------|-----------|
| 1 | Insert elements into the tree |
| 2 | Display the tree |
| 3 | Search for an element |
| 4 | Find the maximum |
| 5 | Find the minimum |
| 6 | Delete an element |
| 7 | Delete the minimum |
| 8 | Delete the maximum |
| 9 | Exit |

## Files

| File | Description |
|------|-------------|
| `main.c` | Menu and user input |
| `rbt.c` | Tree operations, rotations and balancing |
| `rbt.h` | Data types and function declarations |

## Build and run

```bash
gcc main.c rbt.c -o rbt
./rbt
```

## Sample output

After inserting 10, 20 and 30 and choosing Display:

```
(10)--(RED->0) (20)--(BLACK->1) (30)--(RED->0)
```
