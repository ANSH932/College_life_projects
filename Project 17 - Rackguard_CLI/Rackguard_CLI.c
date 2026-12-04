#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(){
		int PIN, attempt = 3, user;
		while (attempt){
			system("clear");
			printf("Number of attempts left: %d\n", attempt);
			printf("Enter 4-digit Authorization Code: ");
			if (scanf("%d", &PIN) != 1){
				int c;
				while ((c = getchar()) != '\n' && c != EOF);
				printf("[ERROR] Invalid format. Numbers only. Attempts unchanged.\n");
				sleep(2);
				continue;
			}
			if (PIN==4927){
				printf("[GRANTED] Access authorized. Welcome to RackGuard_CLI.\n");
				sleep(2);
				break;
			}
			else if (PIN<1000 || PIN>9999){
				system("clear");
				printf("[ERROR] Invalid format. Enter a 4-digit code (1000-9999). Attempts unchanged.\n");
				sleep(2);
				continue;
			}
			else{
				system("clear");
				printf("[DENIED] Incorrect code. Attempts remaining: %d\n", --attempt);
				sleep(2);
			}
		}
		if (attempt!=0){
			do{
				system("clear");
				printf("=== RACKGUARD CONTROL MENU ===\n1: Live Packet Stream Audit\n2: Server Thermal Stress Test\n3: Security Key Integrity Check\n4: Shutdown\nSelect option: ");
				if (scanf("%d", &user) == 1){
					int num = 1, streak = 0, large = 0, small = 1501, bytes = 0;
					float count = 0;
					switch(user){
						case 1:
							while (num){
								if (streak==3){
									printf("CRITICAL: DDoS BURST DETECTED\n");
									sleep(2);
									break;
								}
								system("clear");
								printf("--- LIVE PACKET STREAM AUDIT (Enter 0 to finish) ---\n");
								printf("Enter packet size (bytes): ");
								if (scanf("%d", &num) == 1){
									if (num<0){
										printf("[WARNING] Corrupted packet ignored.\n");
										sleep(2);
									}
									else if (num>0 && num<=1500){
										streak = 0;
										printf("[OK] Normal packet logged.\n");
										sleep(2);
										count++;
										bytes += num;
										if (large-num<=0){
											large = num;
										}
										if (num/small==0){
											small = num;
										}
									}
									else if (num==0){
										if (count==0){
											printf("No valid packets to audit.\n");
											sleep(2);
											break;
										}
										else{
											printf("--- AUDIT REPORT ---\nTotal Valid Packets : %.0f\nTotal Bytes         : %d\nAverage Packet Size : %.2f bytes\nLargest Packet      : %d bytes\nSmallest Packet     : %d bytes\n", count, bytes, bytes/count, large, small);
											sleep(5);
											break;
										}
									}
									else{
										streak++;
										printf("[ALERT] Oversized packet detected! (Consecutive threat %d/3)\n", streak);
										sleep(2);
									}
								}
							}
							break;
						case 2:
							break;
						case 3:
							break;
						case 4:
							printf("Shutting down RackGuard_CLI... Goodbye.\n");
							sleep(2);
							return 0;
							break;
						default:
							system("clear");
							printf("Please enter a valid number\n");
							sleep(2);
							break;
					}
				}
				else{
					system("clear");
					printf("[ERROR] Invalid option. Please select 1-4.\n");
					sleep(2);
				}
			}while(user!=4);
		}
		else printf("[LOCKOUT] Maximum attempts reached. System locked. Exiting...\n");
		sleep(2);
		return 0;
}
