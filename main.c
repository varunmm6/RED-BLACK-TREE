#include "rbt.h"

/* Prints the menu of operations the user can choose from */
static void print_menu()
{
    printf("=================================\n");
    printf("1.Create a tree\n");
    printf("2.Display\n");
    printf("3.Search a node\n");
    printf("4.Find Maximum node in Tree\n");
    printf("5.Find Minimum node in Tree\n");
    printf("6.Deletion\n");
    printf("7.Delete Minimum node\n");
    printf("8.Delete Maximum Node\n");
    printf("9.Exit\n");
    printf("=================================\n");
}

int main()
{
    /* root is the top of the tree (NULL means the tree is empty) */
    tree_t *root = NULL;
    /* node holds the result of a search */
    tree_t *node;
    int choice;
    /* item is the value typed by the user, value receives the min/max from find functions */
    data_t item, value;
    char option;

    /* Keep showing the menu until the user exits or input ends */
    while (1)
    {
        print_menu();
        printf("Enter the choice : ");
        /* Stop the program if the input is not a valid number */
        if (scanf("%d", &choice) != 1)
            break;

        switch (choice)
        {
        case 1: /* Create a tree */
            /* Keep reading elements and inserting them until the user says no */
            do
            {
                printf("Enter the element : ");
                scanf("%d", &item);

                /* Remember if the tree was empty, as the first insert prints nothing extra */
                int first = (root == NULL);

                /* insert() adds the node and rebalances; it fails on duplicates */
                if (insert(&root, item) == FAILURE)
                {
                    printf("Insert failed (duplicate or no memory)\n");
                }
                /* Show the balanced tree (not needed for the very first element) */
                else if (!first)
                {
                    printf("Now Tree is balance\n");
                    display(root);
                    printf("\n");
                }

                printf("Do u want to contiune(y/n) : ");
                scanf(" %c", &option);
            } while (option == 'y' || option == 'Y');
            break;

        case 2: /* Display */
            /* Print all nodes in sorted order with their colors */
            printf("Display\n");
            printf("---------------------------------------------------------\n");
            display(root);
            printf("\n---------------------------------------------------------\n");
            printf("\n");
            break;

        case 3: /* Search */
            printf("Enter the element which u want to search from the red black tree : ");
            scanf("%d", &item);

            /* search() returns the node if found, otherwise NULL */
            node = search(root, item);
            if (node == NULL)
            {
                printf("Node not found\n");
            }
            else
            {
                printf("Node is found ");
                print_node(node);
                printf("\n");
            }
            break;

        case 4: /* Find maximum */
            /* find_maximum() fails only when the tree is empty */
            if (find_maximum(&root, &value) == FAILURE)
            {
                printf("Tree is empty\n");
            }
            else
            {
                /* Search the max value again to get its node and print its color */
                node = search(root, value);
                printf("Maximum node in the given Red Black Tree is : ");
                print_node(node);
                printf("\n");
            }
            break;

        case 5: /* Find minimum */
            /* find_minimum() fails only when the tree is empty */
            if (find_minimum(&root, &value) == FAILURE)
            {
                printf("Tree is empty\n");
            }
            else
            {
                /* Search the min value again to get its node and print its color */
                node = search(root, value);
                printf("Minimum node in the given Red Black Tree is : ");
                print_node(node);
                printf("\n");
            }
            break;

        case 6: /* Deletion */
            printf("Enter the node which u want to delete: ");
            scanf("%d", &item);

            /* delete() removes the node and rebalances; it fails if the value is not in the tree */
            if (delete(&root, item) == FAILURE)
            {
                printf("Node not found, deletion failed\n");
            }
            break;

        case 7: /* Delete minimum */
            /* Nothing to delete from an empty tree */
            if (root == NULL)
            {
                printf("Tree is empty\n");
                break;
            }
            /* Show the tree before and after removing the smallest node */
            printf("Tree Before deleting the minimum node:\n");
            display(root);
            printf("\n");

            delete_minimum(&root);

            printf("Tree After deleting the minimum node:\n");
            display(root);
            printf("\n");
            break;

        case 8: /* Delete maximum */
            /* Nothing to delete from an empty tree */
            if (root == NULL)
            {
                printf("Tree is empty\n");
                break;
            }
            /* Show the tree before and after removing the largest node */
            printf("Tree Before deleting the maximum node:\n");
            display(root);
            printf("\n");

            delete_maximum(&root);

            printf("Tree After deleting the maximum node:\n");
            display(root);
            printf("\n");
            break;

        case 9:
            /* Free all nodes before exiting */
            free_tree(root);
            return 0;

        default:
            printf("Invalid choice\n");
        }
    }

    /* Free all nodes if the loop ended because of bad input */
    free_tree(root);
    return 0;
}