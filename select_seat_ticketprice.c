#include <stdio.h>

#define ROWS 5
#define COLS 8

int seats[ROWS][COLS];

//show the seat map
void showseats()
{
    int r,c;
    printf ("   ");
    for (c = 0; c < COLS ; c++)
    {
        printf (" %d ",c+1);
    }
    printf ("\n");

    for(r = 0; r < ROWS ;r++)
    {
        printf (" %c ",'A'+r);

        for ( c= 0; c < COLS; c++)
        {
            if (seats[r][c] == 0)
            {
                printf ("[ ]");
            }
            else
            {
                printf ("[X]");
            }
        }
        printf ("\n");
    }
}

//check if a seat empty or not
int isavailable(int r, int c)
{
    if (seats[r][c] == 0)
    {
        return 1;
    }
    return 0;
}


// calculate the ticket price same for every seat
float calculateprice(float base)
{
    return base;
}

//Book one seat.returns the price if booked .0 if the book failed
float bookseat (float baseprice)
{
    char row;
    int col,r,c;
    showseats();

    printf ("\nEnter seat (example B 4): ");
    scanf (" %c %d",&row,&col);

    if (row >= 'a' && row <= 'z')
    {
        row = row - 32;
    }
    r = row - 'A';
    c = col - 1;
    if (r < 0 || r >= ROWS || c  < 0 || c >= COLS)
    {
        printf ("Invalid seats!\n");
        return 0;
    }
    if (isavailable(r, c) == 0)
    {
        printf ("seat already booked!\n");
        return 0;
    }
    seats[r][c] = 1;
    printf ("Seat %c%d booked! price = %.2f taka\n",row,col,calculateprice(baseprice));
    return calculateprice(baseprice);
}

int main()
{
    float price = bookseat(400);
    printf ("Total: %.2f\n",price);
    return 0 ;
}
