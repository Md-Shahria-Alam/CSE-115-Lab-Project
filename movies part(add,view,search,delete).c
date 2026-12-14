#include<stdio.h>
#include<string.h>
#include<stdlib.h>
int checkSameID(int id);
void addMovie();
void viewAllMovies();
void searchMovie();
void deleteMovie();
struct Movie
{
    int movieID;
    char name[50];
    char genre[50];
    char duration[100];
};
int checkSameID(int id)
{
    struct Movie m;
    FILE *fp = fopen("movie.txt", "r");
    if(fp==NULL)
        return 0;
    while(fscanf(fp, " Movie Name: %[^\n]", m.name) == 1)
    {
        fscanf(fp, " Movie ID: %d", &m.movieID);
        fscanf(fp, " Genre: %[^\n]", m.genre);
        fscanf(fp, " Duration: %[^\n]", m.duration);
        if(m.movieID==id){
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}
void addMovie()
{
    struct Movie m;
    FILE *fp = fopen("movie.txt", "a");
    if(fp==NULL)
    {
        printf("\nCannot open the file!\n");
        return;
    }
    printf("\nEnter Movie Name: ");
    scanf(" %[^\n]", m.name);
    printf("Enter Movie ID: ");
    scanf("%d", &m.movieID);
    if(checkSameID(m.movieID)){
        printf("\nID already exists!\n");
        fclose(fp);
        return;
    }
    printf("Enter Genre: ");
    scanf(" %[^\n]", m.genre);
    printf("Enter Duration: ");
    scanf(" %[^\n]", m.duration);
    fprintf(fp, "Movie Name: %s\n", m.name);
    fprintf(fp, "Movie ID: %d\n", m.movieID);
    fprintf(fp, "Genre: %s\n", m.genre);
    fprintf(fp, "Duration: %s\n", m.duration);
    fclose(fp);
    printf("\nMovie added Successfully!\n");
}
void viewAllMovies()
{
    struct Movie m;
    FILE *fp = fopen("movie.txt", "r");
    if(fp==NULL){
        printf("\nNo movies found!\n");
        return;
    }
    while(fscanf(fp, " Movie Name: %[^\n]", m.name) == 1)
    {
        fscanf(fp, " Movie ID: %d", &m.movieID);
        fscanf(fp, " Genre: %[^\n]", m.genre);
        fscanf(fp, " Duration: %[^\n]", m.duration);
        printf("\nMovie Name: %s\n", m.name);
        printf("Movie ID: %d\n", m.movieID);
        printf("Genre: %s\n", m.genre);
        printf("Duration: %s\n", m.duration);
    }
    fclose(fp);
}
void searchMovie()
{
    struct Movie m;
    FILE *fp = fopen("movie.txt", "r");
    int findID;
    int found = 0;
    if(fp==NULL){
        printf("\nNo movies in file!\n");
        return;
    }
    printf("\nEnter Movie ID to search: ");
    scanf("%d", &findID);
    while(fscanf(fp, " Movie Name: %[^\n]", m.name) == 1)
    {
        fscanf(fp, " Movie ID: %d", &m.movieID);
        fscanf(fp, " Genre: %[^\n]", m.genre);
        fscanf(fp, " Duration: %[^\n]", m.duration);
        if(m.movieID==findID){
            printf("\n===== Movie Found =====\n");
            printf("Movie Name: %s\n", m.name);
            printf("Movie ID: %d\n", m.movieID);
            printf("Genre: %s\n", m.genre);
            printf("Duration: %s\n", m.duration);
            found = 1;
            break;
        }
    }
    if(found==0){
        printf("\nMovie with this ID can not found!\n");
    }
    fclose(fp);
}
void deleteMovie()
{
    struct Movie m;
    FILE *fp, *temp;
    int delID;
    int found = 0;
    fp = fopen("movie.txt", "r");
    if(fp==NULL){
        printf("\nNo movies!\n");
        return;
    }
    temp = fopen("temp.txt", "w");
    if(temp==NULL){
        printf("\nCan not create temp file!\n");
        fclose(fp);
        return;
    }
    printf("\nEnter Movie ID to delete: ");
    scanf("%d", &delID);
    while(fscanf(fp, " Movie Name: %[^\n]", m.name) == 1)
    {
        fscanf(fp, " Movie ID: %d", &m.movieID);
        fscanf(fp, " Genre: %[^\n]", m.genre);
        fscanf(fp, " Duration: %[^\n]", m.duration);
        if(m.movieID!=delID){
            fprintf(temp, "Movie Name: %s\n", m.name);
            fprintf(temp, "Movie ID: %d\n", m.movieID);
            fprintf(temp, "Genre: %s\n", m.genre);
            fprintf(temp, "Duration: %s\n", m.duration);
        }
        else{
            found = 1;
        }
    }
    fclose(fp);
    fclose(temp);
    remove("movie.txt");
    rename("temp.txt", "movie.txt");
    if(found==1){
        printf("\nMovie deleted successfully!\n");
    }
    else{
        printf("\nCan not find this ID!\n");
    }
}
int main()
{
    int choice;
    do{
        printf("\n===== Movie Management System =====\n");
        printf("1. Add Movie\n");
        printf("2. View All Movies\n");
        printf("3. Search Movie\n");
        printf("4. Delete Movie\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1: addMovie(); break;
            case 2: viewAllMovies(); break;
            case 3: searchMovie(); break;
            case 4: deleteMovie(); break;
            case 5:
                printf("\nExit the system.\n");
                break;
            default:
                printf("\nInvalid choice!\n");
        }
    }while(choice!=5);
    return 0;
}

