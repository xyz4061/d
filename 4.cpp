#include <iostream>
#include <queue>
#include <vector>
using namespace std;

// Node structure for Huffman Tree
struct Node
{
    char data;
    int freq;
    Node *left, *right;

    Node(char data, int freq)
    {
        this->data = data;
        this->freq = freq;
        left = right = NULL;
    }
};

// Comparator for priority queue
struct compare
{
    bool operator()(Node *l, Node *r)
    {
        return l->freq > r->freq;
    }
};

// Function to print Huffman Codes
void printCodes(Node *root, string str)
{
    if (!root)
        return;

    // Leaf node
    if (root->data != '$')
    {
        cout << root->data << " : " << str << endl;
    }

    printCodes(root->left, str + "0");
    printCodes(root->right, str + "1");
}

// Function to build Huffman Tree
void HuffmanCoding(char data[], int freq[], int size)
{
    priority_queue<Node *, vector<Node *>, compare> pq;

    // Create leaf nodes and insert into priority queue
    for (int i = 0; i < size; i++)
    {
        pq.push(new Node(data[i], freq[i]));
    }

    // Build Huffman Tree
    while (pq.size() != 1)
    {
        Node *left = pq.top();
        pq.pop();

        Node *right = pq.top();
        pq.pop();

        // Internal node
        Node *top = new Node('$', left->freq + right->freq);

        top->left = left;
        top->right = right;

        pq.push(top);
    }

    // Print Huffman Codes
    cout << "\nHuffman Codes:\n";
    printCodes(pq.top(), "");
}

int main()
{
    int n;

    cout << "Enter number of characters: ";
    cin >> n;

    char data[n];
    int freq[n];

    cout << "Enter characters:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> data[i];
    }

    cout << "Enter frequencies:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> freq[i];
    }

    HuffmanCoding(data, freq, n);

    return 0;
}