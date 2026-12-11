int secondLargest(Node* root)
{
    if (root == NULL)
        return -1;

    Node* parent = NULL;
    Node* current = root;

    while (current->right != NULL)
    {
        parent = current;
        current = current->right;
    }

    // If largest node has a left subtree
    if (current->left != NULL)
    {
        current = current->left;

        while (current->right != NULL)
            current = current->right;

        return current->data;
    }

    // Otherwise, parent is second largest
    return parent->data;
}