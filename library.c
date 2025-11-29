#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef char string[100];
typedef struct {
  string title;
  string author;
  int isbn;
  int yearOfPublication;
}Book;

Book* creatingArray(int startSize, int finalSize,Book *library);
int searchingBook(Book *Library, int size);
void display(Book *library, int size);


int main() {
  int size = 5;
  Book *library = malloc(size * sizeof(Book));
  strcpy(library[0].title, "Data Analysis Fundamentals"); strcpy(library[0].author, "Mikaeel"); library[0].isbn = 123456; library[0].yearOfPublication = 2025;
  strcpy(library[1].title, "Pointers in C"); strcpy(library[1].author, "Brian Kernighan"); library[1].isbn = 654321; library[1].yearOfPublication = 1988;
  strcpy(library[2].title, "Discrete Mathematics"); strcpy(library[2].author, "Kenneth Rosen"); library[2].isbn = 111222; library[2].yearOfPublication = 2012;
  strcpy(library[3].title, "The C Programming Language"); strcpy(library[3].author, "Kernighan & Ritchie"); library[3].isbn = 333444; library[3].yearOfPublication = 1978;
  strcpy(library[4].title, "Introduction to Algorithms"); strcpy(library[4].author, "Cormen et al."); library[4].isbn = 555666; library[4].yearOfPublication = 2009;


  int choice = 0;

  
  while (choice !=4) {
    printf("What do you prefer to do : \n 1. Add a new book to library \n 2. Display all the books in the library\n 3. searching by titles\n 4. Exit\nyour choice : ");
    scanf("%d", &choice);
    
    switch(choice) {
      case 1 :
        int finalSize = 0;
        creatingArray(size, finalSize,library);
        size = finalSize;
      break;
      
      case 2 :
        display(library,size);
      break;
      
      case 3 :
        searchingBook(library, size);
      break;
      case 4 : 
        printf("I hope you enjoyed our services.\n");
      break;
      default :
      "Print you can just Enter the number between 1 to 4 ";
    }

  }

    return 0;
  }

Book* creatingArray(int startSize, int finalSize, Book *library) {
  int addNum = 0;
  printf("Enter the number of Books: ");
  scanf("%d", &addNum);
  finalSize = startSize + addNum;
  library = realloc(library ,finalSize * sizeof(Book));
  if(library == NULL) return NULL;

  for(int i = startSize; i < finalSize ; i++) {
    printf("Enter the title of %dth Book : ",i+1);
    fgets(library[i].title, sizeof(library[i].title), stdin);
    library[i].title[strcspn(library[i].title, "\n")] = 0;

    printf("Enter the name of author of the %dth book : ", i+1);
    fgets(library[i].author, sizeof(library[i].author), stdin);
    library[i].author[strcspn(library[i].author, "\n")] = 0;

    printf("Enter the ISBN of %dth book : ",i+1);
    scanf("%d", &library[i].isbn);

    printf("Enter the year of pubilication of the %dth book : ");
    scanf("%d", &library[i].yearOfPublication);
  }

}
int searchingBook(Book *library, int size) {
  string titleSearch = "\0";
  int index = -1;
  printf("Enter the titel of the book that you want to find : ");

  fgets(titleSearch, strlen(titleSearch), stdin);

  titleSearch[strcspn(titleSearch, "\0")] = 0;

  for(int i = 0; i < size ; i++) {
    if(strcmp(library[i].title, titleSearch) ==0) {
      index = i;
      return index;
    }
  }
}

void display(Book *library, int size) {

    for(int i = 0; i < size ; i++ ) {
    printf("%d- title: %s , author: %s, ISBN: %d, publication year : %d\n", i+1 , library[i].title, library[i].author, library[i].isbn, library[i].yearOfPublication);
  }
}