//Chris Pinola shell.c for Project C
main(){

	int i;
	char line[80];
	char filename[7];
	char buffer[13312];
	int sectorsRead;

	while(1){
		syscall(0, "SHELL> ", 0, 0);
		syscall(1, line, 0, 0);

		i = 0;
		while(i < 6 && line[5+i] != 0 && line[5+i] != 0xa && line[5+i] != 0xd && line[5+i] != ' '){
			filename[i] = line[5+i];
			i++;
		}
		filename[i] = '\0';

		if(line[0]=='t' && line[1]=='y' && line[2]=='p' && line[3]=='e' && line[4]==' '){
			syscall(3, filename, buffer, &sectorsRead);
			if(sectorsRead > 0){
				syscall(0, buffer, 0, 0);
			}
			else{
				syscall(0, "File not found\r\n", 0, 0);
			}
		}
		else if(line[0]=='e' && line[1]=='x' && line[2]=='e' && line[3]=='c' && line[4]==' '){

			syscall(3, filename, buffer, &sectorsRead);
			if(sectorsRead > 0){
				syscall(4, filename, 0, 0);
			}
			else{
				syscall(0, "Program doesnt exist\r\n", 0, 0);
			}
		}
		else{
			syscall(0, "Invalid Command\r\n", 0, 0);
		}
	}
}
