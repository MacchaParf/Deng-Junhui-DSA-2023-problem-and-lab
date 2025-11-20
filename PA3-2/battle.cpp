#include <cstdio>
#include <cstdlib>
int main(){
    
    system("g++ stabbing3.cpp -o sta");
    system("g++ stabbing2.cpp -o sta2");
    system("g++ testcase.cpp -o testcase");
    
    for(int i=0;i<5;i++)
    {
        system("./testcase");
        system("./sta < test_case.txt > ans1.txt");
        system("./sta2 < test_case.txt > ans2.txt");
        if(system("diff ans1.txt ans2.txt"))
        {
            printf("Wrong Answer\n");
            break;
        }
        else{
            printf("Accepted\n");}
    }
    printf("Accepted\n");
    return 0;

}
