///// parameter space alpha X beta /////

#include<math.h>
#include<stdio.h>
#include<stdlib.h>

#define NR_END 1
#define FREE_ARG char*
#define N 6

FILE *o;

void derivs(double y[],double df[],double alpha1, double beta);
double *dvector(long nl,long nh);
void free_dvector(double *v, long nl, long nh);
void nrerror(char error_text[]);

int main(void)
{
 int n,j,i;
 double x[N+2],t,h,a[N+2],b[N+2],c[N+2],*df,*y,alpha1,beta;

 y=dvector(1,N);
 df=dvector(1,N);

 o=fopen("data.dat","wt");

 for(alpha1=0.00001;alpha1<=0.001;alpha1=alpha1+0.00001)
  {
   for(beta=0.00000001;beta<=0.0000001;beta=beta+0.000000001)
     {
 
      //// initial condition ///

      x[1]=1000.0;
      x[2]=40.0;
      x[3]=80000.0;
      x[4]=0.0;
      x[5]=0.0;
      x[6]=0.0;
 
      t=0.0;   /// initial time
      h=0.01;  /// step
      n=146000;
 
      ///////////////////

      for(j=1;j<=n;j++)
	{
	 t=t+h;
    
	 for(i=1;i<=N;i++)
	   y[i]=x[i];

	 ///////////////////////////////////
	 ///////// Runge-Kutta /////////////
	 ///////////////////////////////////  
   
	 derivs(y,df,alpha1,beta);
	 for(i=1;i<=N;i++)
	   {
	    a[i]=h*df[i];
	    y[i]=x[i]+a[i]/2;
	   }
	 derivs(y,df,alpha1,beta);
	 for(i=1;i<=N;i++)
	   {
	    b[i]=h*df[i];
	    y[i]=x[i]+b[i]/2;
	   }
	 derivs(y,df,alpha1,beta);
	 for(i=1;i<=N;i++)
	   {
	    c[i]=h*df[i];
	    y[i]=x[i]+c[i];
	   }
	 derivs(y,df,alpha1,beta);   
	 for(i=1;i<=N;i++)
	   x[i]=x[i]+(a[i]+h*df[i])/6+(b[i]+c[i])/3.0;
	}
 
      fprintf(o,"%.12f %.12f %.12f\n",alpha1,beta,x[4]);
     }
  }
   
   free_dvector(y,1,N);
   free_dvector(df,1,N); 
   fclose(o);
   
   return 0;
}

void derivs(double y[],double df[],double alpha1, double beta)
{
 double nu,rho,alpha,alpha2,omega,xi,lambda,mu,delta,gamma;

 nu=1020.0/365.0;
 rho=1.0/(2.0*365.0);
 alpha2=0.00032621758;
 omega=127.0;
 xi=0.37;
 lambda=1000.0/365.0;
 mu=1.0/(73.0*365.0);
 delta=0.15;
 gamma=0.2;
 
 // Sb=y[1]   Ib=y[2]   Sh=y[3]   Ih=y[4]  Rh=y[5]  T=y[6]

 // alpha=alpha1*sin(2*3.141592654/365.0*(y[6]+omega))+alpha2;
  alpha=alpha1;
 
 df[1]=nu-rho*y[1]-alpha*y[1]*y[2];
 df[2]=alpha*y[1]*y[2]-(rho+xi)*y[2];
 df[3]=lambda-mu*y[3]-beta*y[3]*y[2];
 df[4]=beta*y[3]*y[2]-(mu+delta+gamma)*y[4];
 df[5]=gamma*y[4]-mu*y[5];
 df[6]=1.0;
}

////////////////////////////////
////////////////////////////////

double *dvector(long nl,long nh)
{
 double *v;
   
 v=(double *)malloc((size_t) ((nh-nl+1+NR_END)*sizeof(double)));
 if (!v) nrerror("allocation failure in dvector()");
 return v-nl+NR_END;
}

void free_dvector(double *v, long nl, long nh)
{
 free((FREE_ARG) (v+nl-NR_END));
}

void nrerror(char error_text[])
{
 fprintf(stderr,"Numerical Recipes run-time error...\n");
 fprintf(stderr,"%s\n",error_text);
 fprintf(stderr,"...now exiting to system...\n");
 exit(1);
}


