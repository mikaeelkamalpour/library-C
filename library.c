#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef char string[50];
typedef struct {
  string name;
  string major;
  float grade;
}Student;

Student* creatingStudent(int *size);
void displaying(Student *group1, int size);
int searching(Student *group1, int size);
void printingGoodBye();
void printingWrongInput();
void showingSearchResult(Student *group, int size ,int index);

int main() {
  int size = 0;
  int numChose = 0;
  int index = 0;
  Student *group1;
    while (numChose !=4) {
    printf("What do you prefer to do : \n 1. Add a new book to library \n 2. Display all the books in the library\n 3. searching by titles\n 4. Exit\nyour choice : ");
    scanf("%d", &numChose);
    while(getchar() != '\n');
    
    switch (numChose) {
      case 1 : 
        group1 = creatingStudent(&size);
      break;
      case 2 : 
        displaying(group1, size);
      break;
      case 3 : 
        showingSearchResult(group1 , size , index);
      break;
      case 4 : 
        printingGoodBye();
      break;
      default : 
        printingWrongInput();
    }
  }
    
  return 0;
}
Student* creatingStudent(int *size) {
  int studentNumber = 0;
  printf("How many student do you have? ");
  scanf("%d",&studentNumber);
  while(getchar() != '\n');
  Student *group1 = malloc(studentNumber * sizeof(Student));
  for(int i = 0; i < studentNumber; i++ ) {
    printf("Enter the name of %dth student : ",i+1);
    fgets(group1[i].name, sizeof(group1[0].name), stdin);
    group1[i].name[strcspn(group1[i].name, "\n")] = '\0';
    printf("Enter the major of %dth student : ", i+1);
    fgets(group1[i].major, sizeof(group1[i].major), stdin);
  }
  *size = studentNumber;

  return group1;

}
void displaying(Student *group1 , int size) {
  int studentNumber = size; 
  if(size == 0) {
    printf("There is no student in database!\n");
  }
  for(int i = 0; i < size; i++ ) {
    printf("%d. %s %s", i+1 , group1[i].name , group1[i].major);
  }
}
int searching(Student *group1, int size) {
  string nameSearch = "";
  printf("Which student are you looking for ?  ");
  fgets(nameSearch , sizeof(nameSearch), stdin);
  nameSearch[strcspn(nameSearch, "\n")] = 0;
  
  for(int i = 0; i < size; i++) {
    if(strcmp(group1[i].name, nameSearch) == 0) {
      return i+1;
      break;
    }
  }
  return -1;
}
void printingGoodBye() {
  printf("we hope that you liked our services!\n");
}
void printingWrongInput() {
  printf("You need to Enter just a number between 1 to 4\n");
}
void showingSearchResult(Student *group, int size ,int index) {
  index = searching(group , size);
  if(index != -1) {
    printf("the student that you choose is the %d student\n ", index);
  } else {
    printf("The name that you are searching for is not in our list\n");
  }
}
