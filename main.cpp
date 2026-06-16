/* this main is a test file */
#include "BST.h"
#include <string>

// constants
const int A = 1, B = 2, C = 3, D = 4;
const std::string line(50, '-');

int pass = 0, fail = 0;

void divider() {
    std::cout << line << std::endl;
}

void check(std::string label, bool condition) {
    if(condition) {
        std::cout << label << " : PASS" << std::endl;
        pass++;
    } else {
        std::cout << label << " : FAIL" << std::endl;
        fail++;
    }
}

int main() {
    // test 1 - insert and size
    divider();
    BST<int> tree;
    std::cout << "TEST 1 - Insert(), Size(), InOrder(), IsEmpty()" << std::endl;
    check("IsEmpty() should return true", tree.IsEmpty() == true);
    check("Size() should return 0: ", tree.Size() == 0);
    tree.Insert(A);
    tree.Insert(B);
    tree.Insert(C);
    tree.Insert(D);
    std::cout << "InOrder() should print 1 2 3 4 after Insert() x 4:" << std::endl;
    tree.InOrder();
    check("IsEmpty() should return false", tree.IsEmpty() == false);
    check("Size() should now be 4 after Insert() x 4: ", tree.Size() == 4);

    // test 2 - search
    divider();
    std::cout << "TEST 2 - Search()" << std::endl;
    check("Search(A) should return 1: ", tree.Search(A) == true);
    check("Search(B) should return 2: ", tree.Search(B) == true);
    check("Search(C) should return 3: ", tree.Search(C) == true);
    check("Search(D) should return 4: ", tree.Search(D) == true);

    // test 3 - remove / reinsert
    divider();
    std::cout << "TEST 3 - Remove()" << std::endl;
    check("Remove(A) should return true: ", tree.Remove(A) == true);
    check("Size() should now be 3: ", tree.Size() == 3);
    check("Remove(D) should return true: ", tree.Remove(D) == true);
    check("Size() should now be 2: ", tree.Size() == 2);
    std::cout << "InOrder() should print 2 3 after both Removes:" << std::endl;
    tree.InOrder();
    divider();
    std::cout << "Creating tree2 with the same 1 2 3 4:" << std::endl;
    BST<int> tree2;
    tree2.Insert(A);
    tree2.Insert(B);
    tree2.Insert(C);
    tree2.Insert(D);
    tree.InOrder();
    check("Size() should now be back to 4: ", tree2.Size() == 4);
    std::cout << "Removing from middle: " << std::endl;
    check("Remove(B) should return true: ", tree2.Remove(B) == true);
    check("Remove(C) should return true: ", tree2.Remove(C) == true);
    check("Size() should now be 2: ", tree2.Size() == 2);
    std::cout << "InOrder() should now print 1 4" << std::endl;
    tree.InOrder();
    
    // test 4 - PreOrder()
    divider();
    std::cout << "TEST 4 - PreOrder()" << std::endl;
    std::cout << "Should print 1 4: " << std::endl;
    tree.PreOrder();

    // test 5, PostOrder()
    divider();
    std::cout << "TEST 4 - PostOrder()" << std::endl;
    std::cout << "Should print 4 1: " << std::endl;
    tree.PostOrder();
    
    // test 6 Clear(), DestroyTree();
    divider();
    std::cout << "TEST 4 - Clear(), DestroyTree()" << std::endl;
    tree.Clear();
    check("Size should now be 0: " , tree.Size() == 0);
    check("Tree should now be empty: ", tree.IsEmpty() == true);

    std::cout << tree.Size() << std::endl;
    std::cout << tree2.Size() << std::endl;
    // results
    divider();
    std::cout << "RESULTS: " << std::endl;
    std::cout << "PASS : " << pass << std::endl;
    std::cout << "FAIL : " << fail << std::endl;
    std::cout << "if the destructor worked properly, no memory leaks from tree2, check in valgrind: " << std::endl;

    


    return 0;
}