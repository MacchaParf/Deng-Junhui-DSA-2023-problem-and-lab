#include <cstdio>
#include <cstdlib>
int main(){
    
    system("g++ AVL.cpp -o avl");
    system("g++ Splay.cpp -o splay");
    system("g++ testcase.cpp -o testcase");
    
        system("./testcase");
        system("./avl < test_case.txt > avlans.txt");
        system("./splay < test_case.txt > splayans.txt");
        if(system("diff avlans.txt splayans.txt"))
        {
            printf("Wrong Answer\n");
        }
        else{
            printf("Accepted\n");}
    return 0;

}