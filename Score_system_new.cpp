#include <iostream>
#include <stdio.h>
using namespace std;

// NAME: TORI OVERHOLTZER
// STUDENT ID: OVER3363
// University of Idaho 
// CYB2200 Secure Coding and Analysis  
// LAB 1 INPUT VALIDATION 

//This program gets up to 10 scores from a students, calculates the average and final grade

int main()
{
  //------DO NOT CHANGE THESE------
  int scores[10];
  char name[100] = "abc";
  char id[12] = "";
  int number_of_score = 0;
  double average = 0;
  int sum = 0;
  char grade = 'X';
  char comments[5] = "NONE";
  //--------------------------------

  cout << "\n---------------------------------------\n";
  cout << "Welcome to the scoring system!" <<endl;
  cout << "Enter student's name:" ;  
//  scanf("%s", name); 
/* TEMPORARY INPUT BUFFER ISSUE:
Originally, when the name string was captured using scanf(), when a user entered 200 characters it would cause a buffer overflow and many variables throughout the program would be overwritten. 
When fgets was implemented as fgets(name, sizeof(name),stdin) if the user entered 200 characters, fgets would store 99 characters from user input adding the null terminator to the 100th array index, truncating the string stored in the array.
The remaining input would continue to remain in the buffer. 
So, when the program next expected input (in this case a scanf call to get student ID) it already had input in the buffer and would skip asking the user for input because it was using what was already in the buffer. 
The fix to this issue was to clear the buffer after using fgets(). 
The buffer only needed cleared if fgets truncates the string, so by looking for the location of the new line character it was determined if the whole string was stored in the array. 
If the string was truncated, like when the user entered 200 characters but the array can only hold 100 characters, combining a while loop and getchar could be used to continue processing characters until reaching the expected newline character or running out of input (EOF).
This clears out the buffer so the next set of inputs behave as expected. */
  if(fgets(name, sizeof(name), stdin)){
    int flag_newline = 0;
    // Finds NewLine in String to determine if Fgets was truncated or not
    // If newline is found fgets didn't overflow or truncate
    for(int i = 0; name[i] !='\0'; i++){
      if (name[i] == '\n'){
        flag_newline = 1;
        break;
      }
    }
    // If newLine isn't found in string, fgets overflowed and was truncated. 
    // The buffer needs flushed for scanf to work properly 
    // scanf will use whats already in the buffer as input and skip asking for user input or id if buffer isnt cleared
    if(!flag_newline){
      int character;
      // clears the rest of the line from stdin
      while ((character = getchar()) != '\n' && character != EOF);
    }
  }

/* END OF CODE SECTION FOR TEMPORARY INPUT BUFFER ISSUE FIX */  

//  cout << "\nPlease enter student ID: ";
//  scanf("%s", id);
//use getchar for id length check validation probably
int characterc; //holds character returned by getchar
int z; //loop iteration/ id array index
int flag_outofbounds; //flag to determine if more than 9 characters are entered for student ID
do{
  flag_outofbounds = 0;
  cout << "\nPlease enter student ID: ";
  // (sizeof(id))-2 ensures there are only 9 characters read to the id array allocated at size 12 and null is accounted for at end of array 
  for (z = 0; z < (sizeof(id))-2; z++){
    characterc = getchar(); // reads characters
    if(characterc == EOF || characterc == '\n'){
      break; // stops if new line or ned of file is encountered
    }
    id[z]=(char)characterc; // stores the character into id array
  }
  id[z]='\0'; // manually adds the null character at end of id array
  //if input is greater than 9 characters, the 10th character wont be a newline
  if(characterc != '\n' && characterc != EOF){
    printf("Error: Invalid Student ID. Re-enter Student ID.\n");
    flag_outofbounds=1;
    //clears left over characters
    while((characterc=getchar())!='\n' && characterc!=EOF);
  }
} while (flag_outofbounds);

  cout << "Enter up to 10 student's scores (0-100) (if done, enter -1 to stop): ";  
  cout << endl;
  for (int i = 0; i< 10; i++)
    { cout << "Score " << i+1 << ": ";
      int temp;
      cin >> temp;
   
      //  cout << "  temp is " << temp << endl;
      if (temp != -1)
    {
      scores[i] = temp;
      number_of_score++;
      sum = sum + temp;
    }
      else{
    break;
      }
    }
  
  //calculate the average score
  average = sum / number_of_score;
  cout << "Student's name is: " << name << endl;
  cout << "Student has " << number_of_score << " scores, sum is " << sum <<", and the average score is " << average << endl;

  // figure out the final grade, A, B, C, D, or F
  if( average >= 90)
    grade = 'A';
  if(average < 90 and average >= 80)
    grade = 'B';
  if (average < 80 and average >= 70)
    grade = 'C';
  if (average < 70 and average >= 60)
    grade = 'D';
  if (average < 60 and average >= 0)
    grade = 'F';
  
  cout << "Based on the average score, final grade is: " << grade << endl;

  cout << "looks good? (Yes or No)";
  cin.ignore();
  //cin >> comments;  
    
  int k; // loop iteration / array index
    int characterb; // holds character returned by getchar()  
    // Reads characters from input until buffer size is full (including a position for null terminator), 
    // end of file is reached or a new line is encountered
    // (sizeof(comments))-1 ensures last array position for null termination 
    // type cast characterb from int to char to go into comments character array but also handle EOF symbol
    for( k = 0; k < (sizeof(comments))-1; k++){
      characterb = getchar(); //reads character
      if(characterb==EOF || characterb=='\n'){
        break; //stops if new line or end of file is encountered
      }
      comments[k] = (char)characterb; // stores the character into string/array
    }
    comments[k] ='\0'; //manually adds null character to end of string/array   
    // clear the buffer of any left over characters 
    // important if the user typed more characters than sizeof(comments) or if the loop stopped before reading new line
    if(characterb != '\n' && characterb != EOF){
      while((characterb=getchar()) != '\n' && characterb != EOF);
    }
  cout << "Comments - Looks good? - " << comments << endl << endl;
  cout << "Student name: " << name << endl;
  cout << "Student ID: " << id <<endl;
  cout << "Final grade is: " << grade << endl <<endl;

  cout << "Program exits successfully..." <<endl;

}
