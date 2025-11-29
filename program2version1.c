/*********************************************************************
  skeleton code 1
  Henrique Dias Camargo
  purpose...........................
  version1
 **********************************************************************/
#include <stdio.h>
#include <stdlib.h>
struct date
{
	int day;
	int month;
	int year;
};
struct patient
{
	char firstName[20];
	char lastName[20];
	struct date dob;
	float height;
	float weight;
	char medications[4999];
	int medicationsAmount;
};

/*Reading and appeding files functions*/
struct patient readFile( char filename[29] );

/*Displaying files text functions*/
void displayFile( struct patient *p );

/*Validation and sorting*/
void fileNameSort( char fileName[29] );

/*General helper function*/
void cleanBuffer( void );
struct date dateInput( void );

int main ( void )
{
	struct patient p;
	char fileName[29];
	fileNameSort( fileName );
	printf( "%s\n", fileName );
	/*open file and print file*/
	p = readFile( fileName );
	displayFile( &p );
	/*Open file and append to the file*/
}
/*Read and print text file msg*/
void fileNameSort( char fileName[29] )
{
	struct patient p;
	/*Last name*/
	printf( "To access the patient file last name and date of birth"
		   " required\n" );
	printf( "Last Name: " );
	scanf( "%19[^\n]", p.lastName );
	cleanBuffer();
	/*Day of Birth*/
	p.dob = dateInput();
	sprintf( fileName, "%s%02d%02d%04d.hlr", p.lastName,
			p.dob.day, p.dob.month, p.dob.year);
}
/*Opening files and reading and appeding*/

/*Read and print file*/
struct patient readFile( char filename[29] )
{
	struct patient p;
	FILE *pt = fopen( filename, "r" );
	if (!pt)
	{
		printf( "Could not open file: %s\n", filename );
		exit( 1 );
	}
	fscanf( pt, "%19[^,],%19[^,],%d,%d,%d,%f,%f,%4999[^$]", 
			p.firstName, p.lastName, &p.dob.day, &p.dob.month, 
			&p.dob.year, &p.height, &p.weight,p.medications );
	fclose( pt );
	return p;
}	

void displayFile( struct patient *p )
{
	printf( "\t Patient data.\n" );
	printf( "Name:%s %s\n", p->firstName, p->lastName );
	printf( "Date of Birth:%02d %02d %04d\n ", p->dob.day, p->dob.month,
		    p->dob.year);
	/*!!!!!!!!!!!!!!!!!!!!!!!Continue!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
		Create a for loop or maybe while loop to display the 1d array 
		string that separate item by , (Suggestion put a flag at the 
		end of the list)
	*/
}

/*Check the if the user input the correct DOB formart*/
struct date dateInput( void )
{
	struct  date dob;
	
	printf( "Date of birth (DD/MM/YYYY): ");
	
	while ( scanf( "%d/%d/%d", &dob.day, &dob.month, 
		    &dob.year ) != 3 ||dob.day < 1 || dob.day > 31 
			||dob.month < 1 || dob.month > 12 ||
			dob.year > 2025 )
	{
		printf( "Invalid date format. Please use DD/MM/YYYY.\n" );
		printf( "Enter date of birth (DD/MM/YYYY): " );
		cleanBuffer();
	}
	
	cleanBuffer(); 
	return dob;
}

/*Cleans the characters of the buffer*/
void cleanBuffer( void )
{
	while( getchar() != '\n' )
	{
		;	
	}
}
