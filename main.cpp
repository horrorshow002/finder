#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

class Node 
{
    public: 
        int value;
        Node* left;
        Node* right;

        Node(int value): value(value), left(nullptr), right(nullptr){}

};

class Tree 
{
    private:
        Node* root;
        vector<int> v;
        int n; // 2
        int squareN; //4 2**n - 1 = 3
        
        Node* insert_track(Node* root, int index)
        {
            if(index - 1 > squareN - 2) 
                return nullptr;

            root = new Node(v[index - 1]);

            root->left = insert_track(root->left, 2 * index);
            root->right = insert_track(root->right, 2 * index + 1);

            return root;
        }
       
        int max(Node* root, int highest = 0) 
            {
                if(root == nullptr) 
                {
                    return highest;
                }
                highest += root->value;
        
                int highest_left = max(root->left, highest);
                int highest_right = max(root->right, highest);

                return highest_left > highest_right ? highest_left : highest_right;
            }
        
    public:
        void exportDOT(Node* root, ostream& out) 
        {
            if (!root) return;
            if (root->left) {
            out << "    " << root->value << " -> " << root->left->value << ";\n";
            exportDOT(root->left, out);
        }
        if (root->right) 
        {
            out << "    " << root->value << " -> " << root->right->value << ";\n";
            exportDOT(root->right, out);
        }
        }

    void toDOT() {
        cout << "digraph G {\n";
        exportDOT(root, cout);
        cout << "}\n";
    }

    int max() 
    {
        return max(root, 0);
    }

    Tree(int n)
        {
            root = nullptr;
            this->n = n;
            squareN = pow(2, n);
            v.resize(squareN - 1);
            v = {0, 2, 6, 100, 60, 75, 90}; //Change this!

            /*for(int i = 0; i < squareN - 1; i++) 
            {
                v[i] = i + 1;
            }*/

        }
        void insert_track() 
        {
            root = insert_track(root, 1);
        }

};

int main() 
{
    Tree run(3);
    run.insert_track();
    int result = run.max();
    cout << result;
    //run.toDOT();

    return 0;
}