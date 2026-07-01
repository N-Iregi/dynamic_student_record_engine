#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/**
 *
 * 
 *
 */
typedef struct
{
	int id;
	char *name;
	int grade;
} Record;

/**
 * add_students - Adds a new student record to the database.
 * @db: Array of pointers to student records.
 * @number: Pointer to the current number of students in the database.
 *
 * Allocates memory for a new student record and the student's name,
 * reads the student's information from standard input, stores the
 * pointer in the database, and increments the student count.
 */
void add_students(Record **db, int *number)
{
	printf("\nTotal students: %d\n", *number);
	if (*number >= 15)
	{
		printf("Oops! Maximum of 15 students allowed.\n");
		return;
	}
	
	char buffer[256];
	Record *student = malloc(sizeof(Record));
	if (student == NULL)
	{
		printf("Memory allocation failed.\n");
		return;
	}
	printf("Enter ID: ");
	scanf("%d", &student->id);
	getchar(); /* new line remains to be consumed by getchar */
	printf("Enter Name: ");
	fgets(buffer, sizeof(buffer), stdin);
	buffer[strcspn(buffer, "\n")] = '\0';    /* Remove newline */
	student->name = malloc(strlen(buffer) + 1); /* allocate mem for each student */
	if (student->name == NULL)
	{
		free(student);
		printf("Memory allocation failed.\n");
		return;
	}
	strcpy(student->name, buffer);
	printf("Enter Grade: ");
	scanf("%d", &student->grade);
	/* store the pointer student in the db allocated in main */
	db[*number] = student;
	(*number)++;
	printf("Student added successfully!\n");
	printf("Total students: %d\n", *number);
}

/**
 * display_students - Displays all student records.
 * @db: Array of pointers to student records.
 * @number: Number of students currently stored.
 *
 * Prints the student records in a formatted table.
 */
void display_students(Record **db, int number)
{
	int i;
	if (number == 0)
	{
		printf("No students in the database.\n");
		return;
	}
	printf("\n%-4s %-10s %-25s %-10s\n", "No.", "ID", "Name", "Grade");
	for (i = 0; i < number; i++)
	{
		printf("%-4d %-10d %-25s %-10d\n", i + 1, db[i]->id, db[i]->name, db[i]->grade);
	}
}

/**
 * sort_students - Sorts student records by grade.
 * @db: Array of pointers to student records.
 * @number: Number of students currently stored.
 *
 * Sorts the database in descending order by grade. Students with the
 * same grade are sorted alphabetically by name.
 */
void sort_students(Record **db, int number)
{
	int i, j;
	Record *temp;
	if (number < 2)
		return;
	for (i = 0; i < number - 1; i++)
	{
		for (j = 0; j < number - i - 1; j++)
		{
			int should_swap = 0;
			if (db[j]->grade < db[j + 1]->grade)
				should_swap = 1;
			else if (db[j]->grade == db[j + 1]->grade &&
			         strcmp(db[j]->name, db[j + 1]->name) > 0)
				should_swap = 1; /* same grade - alphabetize by name */

			if (should_swap)
			{
				temp = db[j];
				db[j] = db[j + 1];
				db[j + 1] = temp;
			}
		}
	}
	printf("Students sorted by grade (highest to lowest, ties alphabetical).\n");
}

/**
 * calculate_average - Calculates the average student grade.
 * @db: Array of pointers to student records.
 * @number: Number of students currently stored.
 *
 * Return: The average grade of all students.
 */
int calculate_average(Record **db, int number)
{
	int i;
	long sum = 0;
	for (i = 0; i < number; i++)
		sum += db[i]->grade;
	return (sum / number);
}

/**
 * find_top_student - Finds the student with the highest grade.
 * @db: Array of pointers to student records.
 * @number: Number of students currently stored.
 *
 * Return: Pointer to the name of the student with the highest grade.
 */
char *find_top_student(Record **db, int number)
{
	int i, top_index = 0;
	for (i = 1; i < number; i++)
	{
		if (db[i]->grade > db[top_index]->grade)
			top_index = i;
	}
	return db[top_index]->name;
}

/* custom analysis */
void grade_class(int grade)
{
	if (grade >= 80)
		printf("A\n");
	else if (grade >= 70)
		printf("B\n");
	else if (grade >= 60)
		printf("C\n");
	else if (grade >= 50)
		printf("D\n");
	else
		printf("F\n");
}
/* Wraps grade_class so it matches the "void f(Record *)" signature apply() expects */
void classify_student(Record *student)
{
	printf("%s: ", student->name);
	grade_class(student->grade);
}


void quit_app()
{
	printf("\nGoodbye!\n");
}

/**
 * free_all - Frees all dynamically allocated memory.
 * @db: Array of pointers to student records.
 * @number: Number of students currently stored.
 *
 * Frees each student's name, each student record, and finally the
 * database itself.
 */
void free_all(Record **db, int number)
{
	int i;
	for (i = 0; i < number; i++)
	{
		free(db[i]->name);
		free(db[i]);
	}
	free(db);
}

/**
 * apply - Applies a function to every student record.
 * @db: Array of pointers to student records.
 * @number: Number of students currently stored.
 * @function: Function to apply to each student.
 *
 * Iterates through the database and calls the supplied function on
 * every student record.
 */
void apply(Record **db, int number, void (*function)(Record *))
{
	int i;
	for (i = 0; i < number; i++)
		function(db[i]);
}

/**
 * main - Entry point of the student record engine.
 *
 * Presents a menu-driven interface that allows the user to add,
 * display, sort, analyze, and classify student records.
 *
 * Return: Always 0 on success, or 1 on memory allocation failure.
 */
int main()
{
	int count = 0;
	Record **db = malloc(sizeof(Record *) * 15);
	if (db == NULL)
	{
		printf("Memory allocation failed.\n");
		return 1;
	}
	int choice;

	/* One function pointer variable per operation. */
	void (*add_ptr)(Record **, int *)      = add_students;
	void (*display_ptr)(Record **, int)    = display_students;
	void (*sort_ptr)(Record **, int)       = sort_students;
	int  (*average_ptr)(Record **, int)    = calculate_average;
	char *(*top_ptr)(Record **, int)       = find_top_student;
	void (*classify_ptr)(Record *)         = classify_student;
	void (*apply_ptr)(Record **, int, void (*)(Record *)) = apply;
	void (*quit_ptr)(void)                 = quit_app;

	do
	{
		printf("\n---- STUDENT RECORD ENGINE -----\n");
		printf("---- Menu: \n");
		printf("\n1. Add students(max 15 students)");
		printf("\n2. Display all students");
		printf("\n3. Sort students");
		printf("\n4. Calculate average grade");
		printf("\n5. Find top Students");
		printf("\n6. Performance classification(custom analysis)");
		printf("\n7. exit\n");
		printf("Enter your choice: ");
		if (scanf("%d", &choice) != 1)
		{
			/* clear non-numeric input so we don't loop forever */
			while (getchar() != '\n')
				;
			printf("Please enter a number.\n");
			continue;
		}
		switch (choice)
		{
			case 1:
				add_ptr(db, &count);
				break;
			case 2:
				display_ptr(db, count);
				break;
			case 3:
				sort_ptr(db, count);
				break;
			case 4:
				if (count == 0)
					printf("No students in the database.\n");
				else
					printf("Average grade: %d\n", average_ptr(db, count));
				break;
			case 5:
				if (count == 0)
					printf("No students in the database.\n");
				else
					printf("Top student: %s\n", top_ptr(db, count));
				break;
			case 6:
				if (count == 0)
				{
					printf("No students in the database.\n");
					break;
				}
				apply_ptr(db, count, classify_ptr);
				break;
			case 7:
				quit_ptr();
				break;
			default:
				printf("Invalid choice, please try again.\n");
		}
	} while (choice != 7);

	free_all(db, count);
	return 0;
}
