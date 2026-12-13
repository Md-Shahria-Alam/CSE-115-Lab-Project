#include<stdio.h>
#include<stdlib.h>
#include<windows.h>
int main()
{
    return 0;
}

//HEAD DASH FUNCTION
void headdash()
{
    printf("================================================\n");
    
};
void exiting()
{
    char ch;
    printf("\nAre you sure to exit?(Y/N):");
    scanf(" %c",&ch);
    if(ch=='Y' || ch=='y')
    {
        for(int i=5;i>0;i--)
        {
            printf("\r Exiting in :%ds",i);
            fflush(stdout);
            Sleep(1000);//Delay for 1 sec.

        }
        exit(0);
    }
    else if(ch=='n' || ch=='N')
    {
        printf("Continue......");
        return;
    }
    else{
        printf("\nPlease Enter Y/N");
    }
};
//Main Menu Code Section....
int mainmenu()
{
    headdash();//Recall Function..
    printf("             Welcome to Movie Complex         \n");
    headdash();//Recall Function..
    choicepart:
    int choice;
    printf("1.Admin\n");
    printf("2.Customers\n");
    printf("0.Exit");
    printf("\n\nEnter your choice: \n");
    scanf("%d",&choice);
    system("cls");
    if(choice==1)
    {
        admin_login();
    }
    else if(choice==2)
    {
        decisionpart:
        int decision;

        printf("1.Sign Up\n");
        printf("2.Log In\n");
        printf("0.Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &decision);
        system("cls");
        if(decision==1)
        {
            customer_sign_up();
        }
        else if(decision==2)
        {
            customer_login();

        }
        else if(decision==0)
        {
            exiting();
            if(1)
            {
                system("cls");
                goto decisionpart;
            }
        }
        else{
            printf("\nPlease Enter(1,2,0) and try again");
            system("cls");
            goto decisionpart;
        }
    }
    else if(choice==0)
    {
        exiting();//Recall Function..
        if(1)
        {
            system("cls");
            goto choicepart;
            
        }
    }
    else{
         printf("\nPlease Enter(1,2,0) and try again");
            system("cls");//Erasing the previous terminal
            goto choicepart;
    }

};
