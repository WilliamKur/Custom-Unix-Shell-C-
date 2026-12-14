#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <pwd.h>





void arguments(char buffer[], char *argv[]){
        int i = 0;
        char *input = strtok(buffer, " \t");
        while(input != NULL){
                argv[i] = input;

                input = strtok(NULL, " \t");
                i++;
        }
        argv[i] = NULL;

}


void save_hist(char* argv[], FILE* upd){
	for(int i = 0; argv[i] != NULL ; i++){
		if(i > 0){
			fprintf(upd, " ");
		}
		fprintf(upd, "%s", argv[i]);
	}
	fprintf(upd, "\n");

}

void usage_error(){
	fprintf(stderr,"seash: USage error\n");
}


int main(int shell_argc, char *shell_argv[]){
	char reverse[1000][1000];
	char prev[1000] = "";
	char *sign = getpwuid(getuid())->pw_name;
	int index = 0;
	FILE* hist;
	char hist_path[1000];
	int state = 1;
	int status_dollar = -671;
	snprintf(hist_path, sizeof(hist_path), "%s/.seash_history",
        	getpwuid(getuid())->pw_dir);
	char path[1000] = "";
	char temps[1000];
	FILE* input = stdin;
	if(shell_argc > 1){
		if(shell_argc > 2){
			fprintf(stderr,"Usage: %s [script]\n",shell_argv[0]);
			return EXIT_FAILURE;
		}
		if(shell_argc == 2){
			input = fopen(shell_argv[1], "r");
			if(input == NULL){
				perror(shell_argv[1]);
				return EXIT_FAILURE;
			}
			state = 0;
		}
	}
	
	while(1){
		FILE *upd = NULL;
		if(state == 1){
			upd =fopen(hist_path,"a");
			if(upd == NULL){
				perror("open");
				exit(EXIT_FAILURE);
			
			}
		}
		getcwd(path, sizeof(path));
		strcpy(temps,path);
		if(input == stdin){
			printf("%s@🐚 %s$ ",sign, path);
			fflush(stdout);
		}
		char buffer[1000];
		if(fgets(buffer,sizeof(buffer),input) == NULL){
			if(upd != NULL){
				fclose(upd);
			}
			break;
		}
		if(buffer[strlen(buffer) - 1] == '\n'){
			buffer[strlen(buffer) - 1] = '\0';
		}

		char *argv[1000];
		arguments(buffer, argv);
		if(argv[0] == NULL){
			if(upd != NULL){
				fclose(upd);
			}
			continue;
		}
		int argc = 0;
		while(argv[argc] != NULL){
			argc++;
		
		}
		
		if(strcmp(argv[0],"exit") == 0){
			if(argc != 1){
				fprintf(stderr,"seash: Usage error\n");
				if(upd != NULL){
					fclose(upd);
				}
				status_dollar = 1;
				continue;
			}
			if(state == 1){
				status_dollar = 0;
				save_hist(argv, upd);
			}
			if(upd != NULL){
				fclose(upd);
			}
			exit(EXIT_SUCCESS);


		}else if(strcmp(argv[0],"cd") == 0){
			if(argc != 2){
				status_dollar = 1;
				fprintf(stderr,"seash: Usage error\n");
			}else if(strcmp(argv[1],"-") == 0){
				strcpy(temps,path);
				if(index == 0){
					printf("%s\n",path);
					strcpy(prev,temps);
					if(state == 1){
						status_dollar = 0;
						save_hist(argv,upd);
					}
				}else if(chdir(prev) == -1){
					status_dollar = 1;
					perror("cd");
				}else{
					printf("%s\n",prev);
					strcpy(prev,temps);
					if(state == 1){
						status_dollar = 0;
						save_hist(argv,upd);
					}
				}
		
			}else if(chdir(argv[1]) == -1){
				status_dollar = 1;
				perror("cd");
			}else{
				strcpy(reverse[index],path);
				strcpy(prev,temps);
				index ++;
				status_dollar = 0;
				if(state == 1){
					save_hist(argv,upd);
				}
			}


		}else if(strcmp(argv[0],"$?") == 0){
			if(state == 1){
				save_hist(argv,upd);

			}
			if(status_dollar == -671 || argc!=1){
				usage_error();
			}else{
				printf("%d\n",status_dollar);
			}
		}else if(strcmp(argv[0],"history") == 0){
			
			
			if(argc == 2 && argv[1] != NULL && strcmp(argv[1], "-c") == 0){
				if(upd != NULL){
					fflush(upd);
				}
				hist = fopen(hist_path, "w");
				if(hist != NULL){
					fclose(hist);
				}
				status_dollar = 0;
			}else if(argc == 1){
				if(state == 1){
					save_hist(argv,upd);
				}
				if(upd != NULL){
					fflush(upd);
				}
				int o = 1;
				char temp[1000];
				hist = fopen(hist_path, "r");
				if(hist == NULL){
					perror("open");
					if(upd != NULL){
						fclose(upd);
					}
					exit(EXIT_FAILURE);
				}
				while(fgets(temp,sizeof(temp),hist) != NULL){
					if(temp[strlen(temp)-1] == '\n'){
						temp[strlen(temp) - 1] = '\0';
					}
					printf("%u %s\n",o,temp);
					o++;
				}
				status_dollar = 0;
				fclose(hist);
			}else{
				status_dollar = 1;
				fprintf(stderr,"seash: Usage error\n");

			}


         }else if(strcmp(argv[0],"cd") == 0 && index != 0){
             if(chdir(argv[1]) == -1){
                if(strcmp(argv[1],"-") == 0 && index != 0){
					chdir(reverse[index - 1]);
					index--;
					if(state == 1){
						status_dollar = 0;
						save_hist(argv,upd);
					}
                }else{
					status_dollar = 1;
					perror("cd");
                                }
			}else{
				strcpy(reverse[index],path);
				index ++;
				if(state == 1){
					save_hist(argv,upd);
				}
				status_dollar = 0;
			}


		

		}else{
			int l = 0;
			int backstat = 0;

			while(argv[l] != NULL){
				l++;
			}

			if(l > 1 && strcmp(argv[l - 1], "&") == 0){
				backstat = 1;
				argv[l - 1] = NULL;
			}

			int pid  = fork();
			if(pid == 0){
				execvp(argv[0], argv);
				perror(argv[0]);
				status_dollar = 1;
				_exit(EXIT_FAILURE);
			}else if (pid > 0){
				if(backstat == 0){
					int status;
					if(waitpid(pid,&status,0) != -1){
						if(WIFEXITED(status)){
							status_dollar = WEXITSTATUS(status);
							if(status_dollar == 0){
								if(state == 1){
									save_hist(argv, upd);
								}
							}
						}
					}
				}else{
					argv[l - 1] = "&";
					if(state == 1){
						save_hist(argv,upd);
					}
				}
			}else{
				status_dollar = 1;
				perror("fork");
			}
			
		}
		if(upd != NULL){
			fclose(upd);
		}
	}
	
}
