student: stud_main.c stud_add.c stud_del.c stud_show.c stud_mod.c stud_save.c student.h
	gcc -Wall -Wextra stud_main.c stud_add.c stud_del.c stud_show.c stud_mod.c stud_save.c -o student

clean:
	rm -f student
