#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
  int flightNumber;
  char destination[50];
  float price;
  int seatAvailable;
}Flight;

Flight *CreatingArray(int *size);
void addingFlight(Flight *airport, int size, int *currentNumber );
void deletingFlight(Flight *airport, int *currentNumber);
void sortingPrice(Flight *airport, int *currentNumber);
void  bookingSeat(Flight *airport, int *currentNumber);
void displaying(Flight *airport, int *currentNumber);
void savetoFile(Flight *airport ,int *currentNumber);


int main() {
  int flightSize = 50;
  int currentNumber = 0;
  int userChoice = 0;
  Flight *airport = CreatingArray(&flightSize);
   while(userChoice != 7) {
    printf("Enter the number of service that you wanna use : (1 to 7)  ");
    scanf("%d", &userChoice);
    while(getchar() != '\n');
    switch(userChoice) {
      case 1 : 
        addingFlight(airport, flightSize, &currentNumber );
      break;
      case 2:
        deletingFlight(airport, &currentNumber);
      break;
      case 3:
        sortingPrice(airport, &currentNumber);
      break;
      case 4:
        bookingSeat(airport, &currentNumber);
      break;
      case 5:
        displaying(airport, &currentNumber);
      break;
      case 6 : 
        savetoFile(airport ,&currentNumber);
      break;
      case 7 :
        printf("Thankyou for choosing us\n");
      break;
      defualt :
        printf("Choose a number between 1 to 7");
    }
   }

  return 0;
}

Flight* CreatingArray(int *size) {
  Flight *airport = malloc(*size * sizeof(Flight));
  if(airport == NULL) {
    printf("The allocation failed\n");
    return (NULL);
  }
  return airport;
}

void addingFlight(Flight *airport, int size, int *currentNumber ) {
  int addNumber = 0;
  int flightNumber;
  printf("Please Enter the  number flight which you want to add : ");
  scanf("%d",&addNumber);
  while(getchar() != '\n');
  if(size < *currentNumber + addNumber) {
    printf("The airport has no more space for another flight\n");
  }
  else {
    for(int i = *currentNumber; i < *currentNumber + addNumber; i++) {
      int exist = 0;
      printf("Please enter the flight number : ");
      scanf("%d", &flightNumber);
      while(getchar() != '\n');
      for(int j = 0; j < i; j++) {
        if((airport[j].flightNumber == flightNumber)) {
          printf("There is a flight with this number before\n");
          exist = 1;
          addNumber--;
          i--;
          break;
        }
      }
      if(exist) {
        continue;
      }else {

        airport[i].flightNumber = flightNumber;
        printf("What is destination : ");
        fgets(airport[i].destination, sizeof(airport[i].destination), stdin);
        airport[i].destination[strcspn(airport[i].destination, "\n")] = '\0';
        printf("What would be the price : ");
        scanf("%f",&airport[i].price);
        while(getchar() != '\n');
        printf("How many seats are avialble : ");
        scanf("%d",&airport[i].seatAvailable);
        while(getchar() != '\n');
      }
    }
  }
  *currentNumber = addNumber + *currentNumber;
}

void deletingFlight(Flight *airport, int *currentNumber) {
  int deleteFlight = 0;
  printf("Please Enter the flight number that you wanna delete : ");
  scanf("%d", &deleteFlight);
  while(getchar() != '\n');
  for(int i  = 0; i < *currentNumber; i++) {

    if(airport[i].flightNumber == deleteFlight) {
      
      for(int j = i; j < *currentNumber -1 ; j++) {
        airport[j] = airport[j+1];
      }
      (*currentNumber)--;
      break;
    }

  }

}

void sortingPrice(Flight *airport, int *currentNumber) {
  Flight temp;
  for(int i = 0 ; i < *currentNumber; i++) {
    int index =i;
    int min = airport[i].price;
    for(int j = i+1; j < *currentNumber; j++) {
      if(airport[j].price < min) {
        min = airport[j].price;
        index = j;
      }
    }
    temp = airport[index];
    airport[i] = airport[index];
    airport[index] = temp;
  }
  printf("The sorting was successful\n");

}

void  bookingSeat(Flight *airport, int *currentNumber) {
  int flightNumber;
  int found = 0;
  printf("Enter the number of the flight which you want to book : ");
  scanf("%d",&flightNumber);
  while(getchar() != '\n');
  for (int i = 0; i < *currentNumber; i++) {
    if(flightNumber == airport[i].flightNumber) {
      if(airport[i].seatAvailable > 0) {
        airport[i].seatAvailable--;
        printf("The booking was successfull\n");
      }
      else {
        printf("The flight has no seat\n");
      }
      found = 1;

    }
  }
  if(found == 0) {
    printf("there is no flight which matches with that number\n");
  }
}

void displaying(Flight *airport, int *currentNumber) {

  for(int i = 0; i < *currentNumber; i++) {
    printf("%d- Flight Number : %d Destination : %s  Price : %.2f  Seats : %d \n", i+1, airport[i].flightNumber, airport[i].destination, airport[i].price, airport[i].seatAvailable);
  }
}

void savetoFile(Flight *airport ,int *currentNumber) {
  FILE *fp = fopen("aiplane.txt", "w");
  if(fp == NULL) {
    printf("The opening file is failed\n");
  }
  fprintf(fp, "%d\n", *currentNumber);
  for(int i = 0; i < *currentNumber; i++) {
        fprintf(fp,"%d- Flight Number : %d Destination : %s  Price : %.2f  Seats : %d \n", i+1, airport[i].flightNumber, airport[i].destination, airport[i].price, airport[i].seatAvailable);
  }
  fclose(fp);
  printf("Saving data was successfully done\n");
  
}






