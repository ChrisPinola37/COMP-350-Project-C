//Chris Pinola kernel.c for Project C


void printString(char*);
void printChar(char);
void readString(char*);
void readSector(char*, int);
void handleInterrupt21(int, int, int, int);
void readFile(char*, char*, int*);
void executeProgram(char*, name);
void terminate();

void main(){
//	printString("Hello World");
//	char line[80];
//	printString("Enter a line: ");
//	readString(line);
//	printString(line);
//	char buffer[512];
//	readSector(buffer, 30);
//	printString(buffer);
//	makeInterrupt21();
//	interrupt(0x21, 0, 0, 0, 0);
//	interrupt(0x21, 1, line, 0, 0);
//	interrupt(0x21, 0, line, 0, 0);


//	char buffer[13312];   /*this is the maximum size of a file*/
//	int sectorsRead;
//	makeInterrupt21();
//	interrupt(0x21, 3, "messag", buffer, &sectorsRead);   /*read the file into buffer*/ 
//	if (sectorsRead>0)
//		interrupt(0x21, 0, buffer, 0, 0);   /*print out the file*/
//	else
//		interrupt(0x21, 0, "messag not found\r\n", 0, 0);  /*no sectors read? then print an error*/
//	while(1);   /*hang up*/

	makeInterrupt21();
	interrupt(0x21, 4, "shell", 0, 0);
	while(1);
}

void printString(char* string){
	int i = 0;

        while(string[i] != 0x0){
        	printChar(string[i]);
		i++;
        }

}

void printChar(char i){
	i = interrupt(0x10, 0xe*256+i, 0, 0, 0);
}

void readString(char* line){

	int count;
	int i = 0;
	int enter = 0xd;
	int back = 0x8;

	while(1){
		count = interrupt(0x16, 0, 0, 0, 0);

		if(count == enter){
			printChar(enter);
			printChar(0xa);
			break;
		}

		if(count == back){
			line[i--];
			printChar(back);
			printChar(' ');
			printChar(back);
		}

		else{
			line[i++] = count;
			printChar(count);
		}
	}

	line[i++] = 0xa;
	line[i++] = 0x0;
}

void readSector(char* buffer, int sector){

	int ax = 2*256 + 1;
	int bx = buffer;
	int cx = 0*256 + (sector + 1);
	int dx = 0*256 + 0x80;
	interrupt(0x13, ax, bx, cx, dx);
}

void readFile(char* filename, char* buffer, int* sectorsRead){
    char dir[512];
    int fileEntry;
    int i;
    int match;
    int sector;

    *sectorsRead = 0;

    readSector(dir, 2);

    for (fileEntry = 0; fileEntry < 512; fileEntry = fileEntry + 32)
    {
        if (dir[fileEntry] == 0)
            continue;

        match = 1;
        for (i = 0; i < 6; i++)
        {
            if (filename[i] != dir[fileEntry + i])
            {
                match = 0;
                break;
            }
            if (filename[i] == 0)
                break;
        }

        if (match == 1)
        {
            for (i = 6; i < 32; i++)
            {
                sector = dir[fileEntry + i] & 0xFF;
                if (sector == 0)
                    break;
                readSector(buffer, sector);
                buffer = buffer + 512;
                *sectorsRead = *sectorsRead + 1;
            }
            return;
        }
    }

}

void executeProgram(char* name){
	char buffer[13312];
	int sectorsRead;
	int i;

	readFile(name, buffer, &sectorsRead);

	if(sectorsRead == 0){
		printString("Program doesnt exist\r\n");
		return;
	}

	for(i = 0; i < sectorsRead * 512; i++){
		putInMemory(0x2000, i, buffer[i]);
	}
	launchProgram(0x2000);
}

void terminate(){
	char shellname[6];

	shellname[0] = 's';
	shellname[1] = 'h';
	shellname[2] = 'e';
	shellname[3] = 'l';
	shellname[4] = 'l';
	shellname[5] = '\0';
	executeProgram(shellname);
}

void handleInterrupt21(int ax, int bx, int cx, int dx){
//	printString("Hello World (Step 4 test)");

	if(ax == 0){
		printString(bx);
	}
	else if(ax == 1){
		readString(bx);
	}
	else if(ax == 2){
		readSector(bx, cx);
	}
	else if(ax == 3){
		readFile(bx, cx, dx);
	}
	else if(ax == 4){
		executeProgram(bx);
	}
	else if(ax == 5){
		terminate();
	}
	else{
		printString("error");
	}
}
