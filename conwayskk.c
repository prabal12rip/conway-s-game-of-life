#include<stdio.h>
#include<stdlib.h>
#include<windows.h>
#include<conio.h>

#define rows 20
#define cols 40

int countneighbour(int current[rows][cols],int r, int c);
int nextstate(int current[rows][cols],int r, int c);
void nextgen(int current[rows][cols],int next[rows][cols]);
void display(int current[rows][cols]);


int main(){
	int current[rows][cols]={0};
	int next[rows][cols]={0};
	int gen,alive;
	
	printf("Enter initially alive cell :");
	scanf("%d",&alive);
	
	int i,j;
	for(i=1;i<=alive;i++){
		int r,c;
		printf("\nEnter row for the %d th alive cell:",i);
		scanf("%d",&r);
		printf("Enter columb for the %d th alive cell:",i);
		scanf("%d",&c);
		if(r>=0 && r<rows && c>=0&& c<cols){
			current[r][c]=1;
		}
		else{
			printf("\nInvalid position. Cell Ignored.");
		}
	}
	
//	printf("\n\nHow many generation do you want:");
//	scanf("%d",&gen);
	
	int g;
	for(g=0;;g++){
		system("cls");
		printf("\nGeneration :%d",g+1);
		
		display(current);
		printf("\n");
		nextgen(current,next);
		
		for(i=0;i<rows;i++){
			for(j=0;j<cols;j++){
				current[i][j]=next[i][j];
			}	
		}
		
		Sleep(1000);
		if(_kbhit()){
    		break;
		}
	}
	return 0;	
}


int countneighbour(int current[rows][cols],int r, int c){
	int count=0,i,j;
	for(i=r-1;i<=r+1;i++){
		for(j=c-1;j<=c+1;j++){
			if(i>=0 && i<rows && j>=0 && j<cols){
				if(i==r && j==c){
					continue;
				}
				if(current[i][j]==1){
					count++;
				}
			}
		}
	}
	return count;
}


int nextstate(int current[rows][cols],int r,int c){
	int neighbour=countneighbour(current,r,c);
	if(current[r][c]==1){
		if(neighbour<2 || neighbour>3){
			return 0;
		}
		else{
			return 1;
		}
	}
	else{
		if(neighbour==3){
			return 1;
		}
		else{
			return 0;
		}
	}	
}


void nextgen(int current[rows][cols],int next[rows][cols]){
	int i,j;
	for(i=0;i<rows;i++){
		for(j=0;j<cols;j++){
			next[i][j]=nextstate(current,i,j);
		}
	}
}


void display(int current[rows][cols]){
	int i,j;
	for(i=0;i<rows;i++){
		printf("\n");
		for(j=0;j<cols;j++){
			if(current[i][j]==1){
				printf("O");
			}
			else{
				printf(".");
			}
		}
		
	}
}
