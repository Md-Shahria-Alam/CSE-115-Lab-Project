#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<windows.h>

// FUNCTION DECLARATION
void headdash();
void exiting();
int mainmenu();
void admin_login();
void customer_sign_up();
void customer_login();
void admin_panel();
void movie_management();
void add_movie();
void view_movies();
void search_movie();
void showtime_management();
void add_showtime();
void view_showtimes();
void customer_panel();
void booking_menu();
void save_booking();
void view_bookings();
void readLine(char str[], int size);
int readNumber();

char logged_customer[30];

//Member :- Md.Shahria Alam's Part...................
//Mainmenu+Admin Login+Customer Login+Lock Function+Continue Function+Exiting Function..............

int main()
{
    system("cls");

    headdash();
    printf("          MOVIE TICKET MANAGEMENT SYSTEM\n");
    headdash();

    printf("\n              Welcome to Movie Complex\n");
    printf("\n             Loading System");

    for(int i=0;i<5;i++)
    {
        printf(".");
        fflush(stdout);
        Sleep(500);
    }

    system("cls");

    headdash();
    printf("          MOVIE TICKET MANAGEMENT SYSTEM\n");
    headdash();

    printf("\n          System Started Successfully!\n");
    Sleep(1000);

    system("cls");

    mainmenu();

    system("cls");

    headdash();
    printf("       THANK YOU FOR USING OUR SYSTEM!\n");
    headdash();

    printf("\n          Have a Nice Day!\n");

    Sleep(2000);

    return 0;
}

// HELPER FUNCTIONS
void headdash()
{
    printf("================================================\n");
}

void readLine(char str[], int size)
{
    fgets(str,size,stdin);
    str[strcspn(str,"\n")]='\0';
}

int readNumber()
{
    char tmp_in[30];
    readLine(tmp_in,sizeof(tmp_in));
    return atoi(tmp_in);
}

void exiting()
{
    char choice_char;

    printf("\nAre you sure to exit?(Y/N): ");
    scanf(" %c",&choice_char);
    getchar();

    if(choice_char=='Y' || choice_char=='y')
    {
        for(int i=5;i>0;i--)
        {
            printf("\rExiting in :%ds",i);
            fflush(stdout);
            Sleep(1000);
        }

        exit(0);
    }
    else if(choice_char=='n' || choice_char=='N')
    {
        printf("\nContinue......");
        return;
    }
    else
    {
        printf("\nPlease Enter Y/N");
    }
}

// MAIN MENU
int mainmenu()
{
    int choice;

    headdash();
    printf("             Welcome to Movie Complex\n");
    headdash();

    choicepart:

    printf("\n1.Admin\n");
    printf("2.Customers\n");
    printf("0.Exit");

    printf("\n\nEnter your choice: ");
    choice=readNumber();

    system("cls");

    if(choice==1)
    {
        admin_login();
    }
    else if(choice==2)
    {
        int decision;

        decisionpart:

        printf("\n1.Sign Up\n");
        printf("2.Log In\n");
        printf("0.Exit\n");

        printf("\nEnter your choice: ");
        decision=readNumber();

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
            system("cls");
            goto decisionpart;
        }
        else
        {
            printf("\nPlease Enter(1,2,0) and try again");
            Sleep(1000);
            system("cls");
            goto decisionpart;
        }
    }
    else if(choice==0)
    {
        exiting();
        system("cls");
        goto choicepart;
    }
    else
    {
        printf("\nPlease Enter(1,2,0) and try again");
        Sleep(1000);
        system("cls");
        goto choicepart;
    }

    system("cls");
    goto choicepart;

    return 0;
}

// ADMIN LOGIN - FILE SYSTEM
void admin_login()
{
    char username[30], pass[30];
    char file_username[30], file_pass[30];
    char line[100];

    int logged_in = 0;

    FILE *fp=fopen("admin.txt","r");

    if(fp==NULL)
    {
        printf("Admin File Not Found!\n");
        return;
    }

    printf("========== ADMIN LOGIN ==========\n");

    printf("Username: ");
    readLine(username,30);

    printf("Password: ");
    readLine(pass,30);

    while(fgets(line,sizeof(line),fp))
    {
        if(sscanf(line,"%29[^|]|%29[^\n]",
                  file_username,file_pass)==2)
        {
            if(strcmp(username,file_username)==0 &&
               strcmp(pass,file_pass)==0)
            {
                logged_in=1;
                break;
            }
        }
    }

    fclose(fp);

    if(logged_in)
    {
        system("cls");
        printf("Login Successful!\n");
        admin_panel();
    }
    else
    {
        printf("\nInvalid Username or Password!\n");
        Sleep(1500);
    }
}

// ADMIN PANEL
void admin_panel()
{
    int admin_choice;

    adminpart:

    headdash();
    printf("                 ADMIN PANEL\n");
    headdash();

    printf("1.Manage Movies\n");
    printf("2.Manage Showtimes\n");
    printf("3.View All Bookings\n");
    printf("0.Back\n");

    printf("\nEnter your choice: ");
    admin_choice=readNumber();

    system("cls");

    if(admin_choice==1)
    {
        movie_management();
        system("cls");
        goto adminpart;
    }
    else if(admin_choice==2)
    {
        showtime_management();
        system("cls");
        goto adminpart;
    }
    else if(admin_choice==3)
    {
        view_bookings();
        system("cls");
        goto adminpart;
    }
    else if(admin_choice==0)
    {
        return;
    }
    else
    {
        printf("Invalid Choice!\n");
        goto adminpart;
    }
}

// CUSTOMER STRUCTURE
struct Customer
{
    char name[50];
    char username[30];
    char password[30];
};

// CUSTOMER SIGN UP
void customer_sign_up()
{
    struct Customer c;
    struct Customer temp;

    char line_buf[150];

    int user_exists=0;

    FILE *fp;

    printf("========== CUSTOMER SIGN UP ==========\n");

    printf("Enter Full Name: ");
    readLine(c.name,50);

    printf("Enter Username: ");
    readLine(c.username,30);

    fp=fopen("customers.txt","r");

    if(fp!=NULL)
    {
        while(fgets(line_buf,sizeof(line_buf),fp))
        {
            if(sscanf(line_buf,"%49[^|]|%29[^|]|%29[^\n]",
                      temp.name,temp.username,temp.password)==3)
            {
                if(strcmp(temp.username,c.username)==0)
                {
                    user_exists=1;
                    break;
                }
            }
        }

        fclose(fp);
    }

    if(user_exists)
    {
        printf("\nUsername Already Exists!\n");
        Sleep(1200);
        return;
    }

    printf("Enter Password: ");
    readLine(c.password,30);

    fp=fopen("customers.txt","a");

    if(fp==NULL)
    {
        printf("File Opening Error!");
        return;
    }

    fprintf(fp,"%s|%s|%s\n",
            c.name,c.username,c.password);

    fclose(fp);

    printf("\nAccount Created Successfully!\n");
    Sleep(1200);
}

// CUSTOMER LOGIN - FILE SYSTEM
void customer_login()
{
    struct Customer c;

    char username[30], pass[30];
    char line_buf[150];

    int logged_in=0;

    FILE *fp=fopen("customers.txt","r");

    if(fp==NULL)
    {
        printf("No Customer Account Found!\n");
        return;
    }

    printf("========== CUSTOMER LOGIN ==========\n");

    printf("Username: ");
    readLine(username,30);

    printf("Password: ");
    readLine(pass,30);

    while(fgets(line_buf,sizeof(line_buf),fp))
    {
        if(sscanf(line_buf,"%49[^|]|%29[^|]|%29[^\n]",
                  c.name,c.username,c.password)==3)
        {
            if(strcmp(username,c.username)==0 &&
               strcmp(pass,c.password)==0)
            {
                logged_in=1;
                break;
            }
        }
    }

    fclose(fp);

    if(logged_in)
    {
        strcpy(logged_customer,username);

        system("cls");

        printf("Welcome %s!\n",c.name);
        customer_panel();
    }
    else
    {
        printf("\nInvalid Username or Password!\n");
        Sleep(1200);
    }
}

//Member :- Liu's Part...................
//Movie Management+Add Movie+View Movies+Search Movie..............

// MOVIE STRUCTURE
struct Movie
{
    int id;
    char name[50];
    char genre[30];
    float duration;
};

// MOVIE MANAGEMENT
void movie_management()
{
    int movie_choice;

    moviepart:

    headdash();
    printf("             MOVIE MANAGEMENT\n");
    headdash();

    printf("1.Add Movie\n");
    printf("2.View Movies\n");
    printf("3.Search Movie\n");
    printf("0.Back\n");

    printf("\nEnter your choice: ");
    movie_choice=readNumber();

    system("cls");

    if(movie_choice==1)
    {
        add_movie();
        goto moviepart;
    }
    else if(movie_choice==2)
    {
        view_movies();
        goto moviepart;
    }
    else if(movie_choice==3)
    {
        search_movie();
        goto moviepart;
    }
    else if(movie_choice==0)
    {
        return;
    }
    else
    {
        printf("Invalid Choice!\n");
        goto moviepart;
    }
}

void add_movie()
{
    struct Movie m;
    FILE *fp;

    fp=fopen("movies.txt","a");

    if(fp==NULL)
    {
        printf("File Opening Error!");
        return;
    }

    printf("Enter Movie ID: ");
    m.id=readNumber();

    printf("Enter Movie Name: ");
    readLine(m.name,50);

    printf("Enter Genre: ");
    readLine(m.genre,30);

    printf("Enter Duration (Hours): ");
    m.duration=(float)readNumber();

    fprintf(fp,"%d|%s|%s|%.2f\n",
            m.id,m.name,m.genre,m.duration);

    fclose(fp);

    printf("\nMovie Added Successfully!\n");
    Sleep(1000);
}

void view_movies()
{
    struct Movie m;
    char line_buf[200];

    FILE *fp=fopen("movies.txt","r");

    if(fp==NULL)
    {
        printf("No Movie Information Found!\n");
        return;
    }

    headdash();
    printf("                 MOVIE LIST\n");
    headdash();

    while(fgets(line_buf,sizeof(line_buf),fp))
    {
        if(sscanf(line_buf,"%d|%49[^|]|%29[^|]|%f",
                  &m.id,m.name,m.genre,&m.duration)==4)
        {
            printf("\nMovie ID: %d\n",m.id);
            printf("Movie Name: %s\n",m.name);
            printf("Genre: %s\n",m.genre);
            printf("Duration: %.2f Hours\n",m.duration);
            headdash();
        }
    }

    fclose(fp);

    printf("\nPress Enter to continue...");
    getchar();
}

void search_movie()
{
    struct Movie m;

    char target_name[50], line_buf[200];

    int is_found=0;

    FILE *fp=fopen("movies.txt","r");

    if(fp==NULL)
    {
        printf("No Movie Found!\n");
        return;
    }

    printf("Enter Movie Name: ");
    readLine(target_name,50);

    while(fgets(line_buf,sizeof(line_buf),fp))
    {
        if(sscanf(line_buf,"%d|%49[^|]|%29[^|]|%f",
                  &m.id,m.name,m.genre,&m.duration)==4)
        {
            if(strstr(m.name,target_name)!=NULL)
            {
                printf("\nMovie ID: %d\n",m.id);
                printf("Movie: %s\n",m.name);
                printf("Genre: %s\n",m.genre);
                printf("Duration: %.2f Hours\n",m.duration);

                is_found=1;
            }
        }
    }

    if(!is_found)
        printf("\nMovie Not Found!\n");

    fclose(fp);

    printf("\nPress Enter to continue...");
    getchar();
}

//Member :- Aronno's Part...................
//Showtime Management+Add Showtime+View Showtimes+Set Ticket Price..............

// SHOWTIME STRUCTURE
struct Showtime
{
    int movie_id;
    char movie[50];
    char time[30];
    int price;
};

// SHOWTIME MANAGEMENT
void showtime_management()
{
    int st_choice;

    showtimepart:

    headdash();
    printf("             SHOWTIME MANAGEMENT\n");
    headdash();

    printf("1.Add Showtime\n");
    printf("2.View Showtimes\n");
    printf("0.Back\n");

    printf("\nEnter your choice: ");
    st_choice=readNumber();

    system("cls");

    if(st_choice==1)
    {
        add_showtime();
        goto showtimepart;
    }
    else if(st_choice==2)
    {
        view_showtimes();
        goto showtimepart;
    }
    else if(st_choice==0)
    {
        return;
    }
    else
    {
        printf("Invalid Choice!\n");
        goto showtimepart;
    }
}

void add_showtime()
{
    struct Showtime s;

    FILE *fp=fopen("showtimes.txt","a");

    if(fp==NULL)
    {
        printf("File Opening Error!");
        return;
    }

    headdash();
    printf("             ADD SHOWTIME\n");
    headdash();

    printf("Enter Movie ID: ");
    s.movie_id=readNumber();

    printf("Enter Movie Name: ");
    readLine(s.movie,50);

    printf("Enter Showtime (Example: 10:00 AM): ");
    readLine(s.time,30);

    printf("Enter Ticket Price: ");
    s.price=readNumber();

    fprintf(fp,"%d|%s|%s|%d\n",
            s.movie_id,s.movie,s.time,s.price);

    fclose(fp);

    printf("\nShowtime Added Successfully!\n");
    Sleep(1000);
}

void view_showtimes()
{
    struct Showtime s;
    char line_buf[200];

    FILE *fp=fopen("showtimes.txt","r");

    if(fp==NULL)
    {
        printf("No Showtime Information Found!\n");
        return;
    }

    headdash();
    printf("              AVAILABLE SHOWTIMES\n");
    headdash();

    while(fgets(line_buf,sizeof(line_buf),fp))
    {
        if(sscanf(line_buf,"%d|%49[^|]|%29[^|]|%d",
                  &s.movie_id,s.movie,s.time,&s.price)==4)
        {
            printf("\nMovie ID: %d\n",s.movie_id);
            printf("Movie: %s\n",s.movie);
            printf("Showtime: %s\n",s.time);
            printf("Ticket Price: %d Taka\n",s.price);
            headdash();
        }
    }

    fclose(fp);

    printf("\nPress Enter to continue...");
    getchar();
}

//Member :- Mitul's Part...................
//Customer Panel+View Movies+View Details+See Showtimes..............

// CUSTOMER PANEL
void customer_panel()
{
    int cust_choice;

    customerpart:

    headdash();
    printf("             CUSTOMER PANEL\n");
    headdash();

    printf("Welcome Customer: %s\n\n",logged_customer);

    printf("1.View Movies\n");
    printf("2.Search Movie\n");
    printf("3.Movie Details\n");
    printf("4.View Showtime\n");
    printf("5.Book Ticket\n");
    printf("0.Back\n");

    printf("\nEnter your choice: ");
    cust_choice=readNumber();

    system("cls");

    if(cust_choice==1)
    {
        view_movies();
        system("cls");
        goto customerpart;
    }
    else if(cust_choice==2)
    {
        search_movie();
        system("cls");
        goto customerpart;
    }
    else if(cust_choice==3)
    {
        view_movies();
        system("cls");
        goto customerpart;
    }
    else if(cust_choice==4)
    {
        view_showtimes();
        system("cls");
        goto customerpart;
    }
    else if(cust_choice==5)
    {
        booking_menu();
        system("cls");
        goto customerpart;
    }
    else if(cust_choice==0)
    {
        return;
    }
    else
    {
        printf("Invalid Choice!\n");
        goto customerpart;
    }
}

//Member :- Sabbir's Part...................
//Booking Menu+Select Seat+Check Availability+Calculate Price..............

// BOOKING STRUCTURE
struct Booking
{
    int booking_id;
    char username[30];
    int movie_id;
    char movie[50];
    char time[30];
    char seat[10];
    int price;
};

// BOOKING MENU
void booking_menu()
{
    struct Showtime s;
    struct Booking b;

    char line_buf[200];

    int is_found=0;

    FILE *fp=fopen("showtimes.txt","r");

    if(fp==NULL)
    {
        printf("No Showtime Available!\n");
        return;
    }

    printf("========== TICKET BOOKING ==========\n");

    printf("Enter Movie ID: ");
    b.movie_id=readNumber();

    printf("Enter Showtime: ");
    readLine(b.time,30);

    while(fgets(line_buf,sizeof(line_buf),fp))
    {
        if(sscanf(line_buf,"%d|%49[^|]|%29[^|]|%d",
                  &s.movie_id,s.movie,s.time,&s.price)==4)
        {
            if(s.movie_id==b.movie_id &&
               strcmp(s.time,b.time)==0)
            {
                strcpy(b.movie,s.movie);
                b.price=s.price;
                is_found=1;
                break;
            }
        }
    }

    fclose(fp);

    if(!is_found)
    {
        printf("\nShowtime Not Found!\n");
        return;
    }

    printf("\nAvailable Seats:\n");

    printf("A1   A2   A3\n");
    printf("B1   B2   B3\n");
    printf("C1   C2   C3\n");

    printf("\nChoose Your Seat: ");
    readLine(b.seat,10);

    strcpy(b.username,logged_customer);

    save_booking();

    FILE *check=fopen("bookings.txt","a");

    if(check==NULL)
    {
        printf("Booking File Error!");
        return;
    }

    b.booking_id=1001;

    FILE *old=fopen("bookings.txt","r");

    if(old!=NULL)
    {
        struct Booking temp;
        char oldline[200];

        while(fgets(oldline,sizeof(oldline),old))
        {
            if(sscanf(oldline,"%d|",&temp.booking_id)==1)
            {
                if(temp.booking_id>=b.booking_id)
                    b.booking_id=temp.booking_id+1;
            }
        }

        fclose(old);
    }

    fprintf(check,"%d|%s|%d|%s|%s|%s|%d\n",
            b.booking_id,b.username,b.movie_id,
            b.movie,b.time,b.seat,b.price);

    fclose(check);

    printf("\nBooking Successful!\n");
    headdash();

    printf("Booking ID: %d\n",b.booking_id);
    printf("Customer: %s\n",b.username);
    printf("Movie: %s\n",b.movie);
    printf("Showtime: %s\n",b.time);
    printf("Seat: %s\n",b.seat);
    printf("Price: %d Taka\n",b.price);

    headdash();

    printf("\nPress Enter to continue...");
    getchar();
}

//Member :- Nabil's Part...................
//Generate Ticket+Save Booking+View Booking..............

// SAVE BOOKING
void save_booking()
{
    printf("\nProcessing Your Booking...\n");
}

// VIEW ALL BOOKINGS
void view_bookings()
{
    struct Booking b;
    char line_buf[250];

    FILE *fp=fopen("bookings.txt","r");

    if(fp==NULL)
    {
        printf("No Booking Records Found!\n");
        return;
    }

    headdash();
    printf("             ALL BOOKING RECORDS\n");
    headdash();

    while(fgets(line_buf,sizeof(line_buf),fp))
    {
        if(sscanf(line_buf,
                  "%d|%29[^|]|%d|%49[^|]|%29[^|]|%9[^|]|%d",
                  &b.booking_id,b.username,&b.movie_id,
                  b.movie,b.time,b.seat,&b.price)==7)
        {
            printf("\nBooking ID: %d\n",b.booking_id);
            printf("Customer: %s\n",b.username);
            printf("Movie: %s\n",b.movie);
            printf("Showtime: %s\n",b.time);
            printf("Seat: %s\n",b.seat);
            printf("Price: %d Taka\n",b.price);

            headdash();
        }
    }

    fclose(fp);

    printf("\nPress Enter to continue...");
    getchar();
}
