/*********************************************************************
  skeleton code 1
  Henrique Dias Camargo
  purpose...........................
  version1
 **********************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

const int NAMELENGTH = 20;
const int MED = 200;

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
	char medications[200][20];
	int medicationsAmount;
};

struct patient patientData( void );

/*Patient data Input functions*/
void storeData (struct patient);
struct date dateInput( void );

/*personalized conditional test for patient user inputs*/
float heightInput( void );
float weightInput( void );
struct date dateInput( void );
int medicationsInput( struct patient *p );

/*File Manager*/
void fileMaker( struct patient p );

/*Helper function*/
void cleanBuffer( void );
void exitProgram( void );
void cleanScreen( void );

int main( void )
{
	struct patient p;	
	while( 1 )
	{
		p = patientData();
		fileMaker( p );
		/*Conditional test if the user want to keep inputing*/
		exitProgram();
		cleanScreen();
	}		
}
/*Store patient inputs to struct patient*/
struct patient patientData( void )
{
	struct patient p;
	printf( "Enter patient first name: " );
	scanf( " %19[^\n]", p.firstName );
	cleanBuffer();
	printf( "Enter patient second name: " );
	scanf( " %19[^ \n]", p.lastName );
	cleanBuffer();
	p.dob = dateInput();
	printf( "Patient height: " );
	p.height = heightInput();
	p.weight = weightInput();
	medicationsInput( &p );
	return p;
};

/*personalized conditional test for patient user inputs*/

/*Safely stores height*/
float heightInput( void )
{
	struct patient p;
	printf( "Enter the Patient height(e.g 1.8): " );
	while( scanf("%f", &p.height) != 1 || p.height > 2.72 ||
		  p.height == 0 )
	{
		printf( "Invalid height.Please use height(e.g 1.8) format."
			   "(MAXIMUM height 2.73): \n");
		printf( "Enter the Patient height(e.g 1.8): " );
		cleanBuffer();
	}
	cleanBuffer();
	return p.height;
}

/*Safely stores weight*/
float weightInput ( void )
{
	struct patient p;
	printf( "Enter Patient weight (e.g 79.9): " );
	while( scanf( "%f", &p.weight ) != 1 || p.weight == 0 ||
		  p.weight >= 650)
	{
		printf( "Invalid Weight. Please use weight (e.g 79.9)"
			   "format (MAXIMUM weight 650kg)\n" );
		printf( "Enter Patient weight (e.g 79.9): " );
		cleanBuffer();
	}
	cleanBuffer();
	return p.weight;
}

/*Safely stores date (DD/MM/YY*/
struct date dateInput( void )
{
	struct date dob;
	
	printf("Enter date of birth (DD/MM/YYYY): ");
	
	while ( scanf( "%d/%d/%d", &dob.day, &dob.month, &dob.year ) != 3 ||
		   dob.day   < 1 || dob.day   > 31 ||
		   dob.month < 1 || dob.month > 12 ||
		   dob.year > 2025 )
	{
		printf( "Invalid date. Please use DD/MM/YYYY format.\n" );
		printf( "Enter date of birth (DD/MM/YYYY): " );
		cleanBuffer();
	}
	
	cleanBuffer(); 
	return dob;
}
/*Input to the medication list */
int medicationsInput( struct patient *p )
{
	char med[20];
	int i = 0;
	
	printf( "Enter the patient medication (Enter $ to exit)\n" );
	while ( i < 199 )
	{
		printf( "Medication number %d: ", i + 1 );
		scanf( " %19[^\n]", med );
		cleanBuffer();
		
		if ( strcmp( med, "$" ) == 0 )
			break;                    
		strcpy( p->medications[i], med ); 
		i++;
	}
	return p->medicationsAmount = i;
}
/*File manegment functions*/
void fileMaker( struct patient p )
{
	int medAmount = p.medicationsAmount;
	char fileName[50];
	sprintf( fileName, "%s%02d%02d%04d.hlr", p.lastName,
								p.dob.day, p.dob.month, p.dob.year);
	FILE *fp = fopen( fileName,"w" );
	if( !fp )
	{
		printf( "Error Opening the File\n" );
		exit( 1 );
	}
	else
	{
		printf( "File created successfully\n" );
	}
	fprintf( fp, "%s,%s,", p.firstName, p.lastName );
	fprintf( fp, "%d,%d,%d,", p.dob.day,p.dob.month, p.dob.year );
	fprintf( fp, "%.2f,%.2f,", p.height, p.weight );
	
	for( int i = 0; i < medAmount ; i++ )
	{
		fprintf( fp, "%s", p.medications[i] );
		if( i < medAmount -1 )
		{
			fprintf(fp, ",");
		}
	}
	fclose( fp );
}

/*General helper functions*/

/*Clean Buffer*/
void cleanBuffer( void )
{
	while( getchar() != '\n' )
	{
		;	
	}
}
/*Exit the program*/
void exitProgram( void )
{
	while( 1 )
	{
		char test[4];
		printf( "Would you like to keep input patients?(YES/NO): " );
		scanf( "%3[^\n]", test );
		cleanBuffer();
		if( strcmp( test, "NO" ) == 0 || strcmp( test, "no" ) == 0 )
		{
			printf( "Exiting program..." );
			exit(1);
		}
		else if( strcmp( test, "YES" ) == 0 ||
				 strcmp( test, "yes" ) == 0 )
		{
			break;	
		}
		else
		{
			printf( "Invalid input. Please input YES or NO\n\n" );
			continue;	
		}
	}
}
/*Clean screen*/
void cleanScreen( void )
{
	for( int i=0; i<=50 ;i++ )
	{
		printf( "\n" );
	}
}
