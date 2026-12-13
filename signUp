int customer_sign_up()
{
    char username[30];
    char password[50];

        FILE*fileofcustomer=fopen("customer_login_info.txt","a");

        if(fileofcustomer == NULL)
        {
            printf("Sever did no response.\nTry again....\n");
            return 1;
        }
        else{
            printf("Username : ");
            scanf("%29s",username);
            printf("\nPassword : ");
            scanf("%49s",password);

            fprintf(fileofcustomer,"%s %s\n",username,password);
            printf("You succesfully sign up\nGo to mainmenu and sign in\n");
        }

        fclose(fileofcustomer);
        
    
};
