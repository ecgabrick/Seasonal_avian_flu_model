#include<stdio.h>
#include<math.h>
#define N 5
#define M 200
#define tol1 3.0
float ni,pho,alpha,chi,lambda,mi,beta,delta,gama;
void model(float y[],float ydot[]);
int main(){
				int i,j,k,l,ii,jj;
				float h,t,tr,tf,x[N],y[N],ydot[N],c1[N],c2[N],c3[N],
				Sh0,Rh0,Ib0,Ih0,Sb0,u[6],k1,k2,w1,w,xmax,cont[2];
				FILE *fr;
				fr=fopen("parameters_program2.dat","w");				
				//%%%%%%%%%%%%%%%%%--Constants--%%%%%%%%%%%%%%%%%%%%%%%%
				ni=1020.0/365.0; // rate born birds
				pho=1.0/(2*365); // rate death birds susceptible
				alpha=0.0; // rate birds evolve influenza
				chi=0.37; // rate death avian influenza
				lambda=1000.0/365.0; // rate born humans
				mi=1.0/(73.0*365); //  death rate of susceptible, infected, and recovered human
				beta=0.0000000023; // contact rate of infective individuals
				delta=0.15; // death rate by influenza 
				gama=0.2; // recovery rate
				k1=0.00005111486;
				k2=0.00032621758;
				w1=0.9707;
				//%%%%%%%%%%%%%%%%%%%%%%%%%%
				h=0.01;
				tf=1460.0;
				tr=0.0;
				//%%%%%%%%%%%%%%%%--Initial-Conditions--%%%%%%%%%%%%%%%%%
				Sb0=1200.0;
				Ib0=20.0;
				Sh0=80000; //358367.0;
				Ih0=0.0;
				Rh0=0.0;
				//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
				Sb0=600.0;
				for(ii=0;ii<M;ii++){
								w=1.0; xmax=-100.0;
								for(jj=0;jj<M;jj++){
												Ib0=w;
												y[0]=Sb0; // Sb (Susceptible birds)
												y[1]=Ib0; // Ib (Infected birds)
												y[2]=Sh0;	// Sh  (Susceptible human)
												y[3]=Ih0; // Ih (Infected human)
												y[4]=Rh0; // Rh (recovered humans)
												j=k=l=0;
												for(i=0;i<6;i++)
																u[i]=0.0;
												cont[0]=cont[1]=0.0;
												for(t=0.0;t<tf;t=t+h){
																cont[0]+=h;
																beta=0.0000000023;
																if((cont[0]>=180.0)&(cont[0]<=270)){
																				beta=0.0000000023*(1.0+0.0*sin(6.28*cont[1]*0.005));
																				cont[1]+=h;
																}
																if(cont[0]>=365.0)
																				cont[0]=cont[1]=0.0;
																alpha=k1*sin(6.28*(t+w1)/365)+k2;
																u[0]=y[3];
																for(i=0;i<N;i++)
																				x[i]=y[i];
																model(y,ydot);
																for(i=0;i<N;i++){
																				c1[i]=h*ydot[i]; y[i]=x[i]+c1[i]/2.0;
																}
																model(y,ydot);
																for(i=0;i<N;i++){
																				c2[i]=h*ydot[i]; y[i]=x[i]+c2[i]/2.0;
																}
																model(y,ydot);
																for(i=0;i<N;i++){
																				c3[i]=h*ydot[i]; y[i]=x[i]+c3[i];
																}
																model(y,ydot);
																for(i=0;i<N;i++)
																				y[i]=x[i]+(c1[i]+ydot[i]*h)/6.0+(c2[i]+c3[i])/3.0;
																u[1]=y[3];
																if(t>tr){
																				if(u[1]>=u[0]){
																								u[2]=y[3];
																								u[3]=t;
																								j++; k=0;
																				}
																				else
																								k++;
																				if(k*h>=tol1){
																								if(j*h>=tol1){
																												if(u[2]>=u[4]){
																																u[4]=u[2]; u[5]=u[3];
																												}	
																												if(u[2]>0.00001)
																																l++;
																												j=0;
																								}
																				}
																}
												}
												if(u[2]>0.00001)
																if((j*h>=tol1)&&(u[2]>=u[4])){
																				l++; u[4]=u[2]; u[5]=u[3];
																}
												fprintf(fr,"%.12f\t%.12f\t%.12f\t%.12f\t%d\n",Sb0,w,u[4],u[5],l);
												if((u[4]>0.001)&&(w>xmax))
																xmax=w;
												w+=250.0/(M-1);
								}
								Sb0+=600.0/(M-1);
				}
				//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
				fclose(fr); return(0);
}
void model(float y[],float ydot[]){
				ydot[0]=ni-y[0]*(pho+alpha*y[1]);         // dSb/dt
				ydot[1]=y[1]*(alpha*y[0]-pho-chi);        // dIb/dt
				ydot[2]=lambda-y[2]*(mi+beta*y[1]);       // dSh/dt
				ydot[3]=beta*y[2]*y[1]-y[3]*(mi+delta+gama); // dIh/dt
				ydot[4]=gama*y[3]-mi*y[4];                   // dRh/dt
}
