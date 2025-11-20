#include <cstdio>
#include <cstdlib>
int main(){
    system("g++ ac.cpp -o ac");
    system("g++ kmp.cpp -o kmp");
    system("g++ trie.cpp -o trie");
    system("g++ testcase.cpp -o testcase");
    system("./testcase");
    system("./ac < test_case.txt > ac_ans.txt");
    system("./kmp < test_case.txt > kmp_ans.txt");
    system("./trie < test_case.txt > trie_ans.txt");
    if(system("diff ac_ans.txt kmp_ans.txt"))
    {printf("Wrong Answer\n");
    }
    else if(system("diff ac_ans.txt trie_ans.txt"))
    {printf("Wrong Answer\n");
    }
    else
    {printf("Accepted\n");
    }
    return 0;
}
