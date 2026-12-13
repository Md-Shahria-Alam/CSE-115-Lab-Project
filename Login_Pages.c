#include<stdio.h>
#include<string.h>
#include<windows.h>
void lock();
int admin_login();
int customer_login();
int main()
{
    return 0;
}
int customer_login()
{
    typedef struct 
    {
        char username[30];
        char password[50];
    }customer_login_veriable;

    customer_login_veriable customer;
    char username[30];
    char password[20];
    int count=0;
    while(1)
    {
        int found=0;
        printf("Username : ");
        scanf("%29s",username);
        printf("\nPassword : ");
        scanf("%49s",password);
        FILE*fileofcustomer=fopen("customer_login_info.txt","r");

        if(fileofcustomer == NULL)
        {
            printf("Sever did no response.\nTry again....\n");
            return 1;
        }
        while(fscanf(fileofcustomer, "%29s %49s",customer.username,customer.password)==2)
        {
            if(strcmp(username,customer.username)==0 && strcmp(password,customer.password)==0)
            {
                found=1;
                break;
            }
            
        }
        fclose(fileofcustomer);
        if(found==1)
        {
            printf("Log In Succesfully\nLog in ........\n\n");
            break;

        }
        else{
            count++;
            if(count%3==0)
            {
                printf("You are locked for 30s\n");
                lock();
            }
        }
    }
    
};
int admin_login()
{
    typedef struct 
    {
        char username[30];
        char password[50];
    }admin_login_veriable;

    admin_login_veriable admin;
    char username[30];
    char password[20];
    int count=0;
    while(1)
    {
        int found=0;
        printf("Username : ");
        scanf("%29s",username);
        printf("\nPassword : ");
        scanf("%49s",password);
        FILE*fileofadmin=fopen("admin_login_info.txt","r");

        if(fileofadmin == NULL)
        {
            printf("Sever did no response.\nTry again....\n");
            return 1;
        }
        while(fscanf(fileofadmin, "%29s %49s",customer.username,customer.password)==2)
        {
            if(strcmp(username,admin.username)==0 && strcmp(password,admin.password)==0)
            {
                found=1;
                break;
            }
            
        }
        fclose(fileofadmin);
        if(found==1)
        {
            printf("Log In Succesfully\nLog in ........\n\n");
            break;

        }
        else{
            count++;
            if(count%3==0)
            {
                printf("You are locked for 30s\n");
                lock();
            }
        }
    }
    
};
void lock()
{
    for(int i=30;i>0;i--)
    {
        printf("\r Time left:%d",i);
        fflush(stdout);
        Sleep(1000);

    }
};
