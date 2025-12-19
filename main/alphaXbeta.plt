reset
set terminal postscript color enhanced eps 20 size 20cm,9cm
set output 'alphaXbeta.eps'
######################
#set terminal png enhanced font "arial,10" #fontscale 1.0 size 500, 350 
#set terminal png enhanced font "Times, 25"
#set output 'chaos_fig3_Ih.png'
#set terminal jpeg size 1280,1000 enhanced font 'Times, 25' 
#set output 'chaos_fig3_Ih.jpeg'
#############
set yrange [0.0:0.000000009]; #set ytics 0.0000000045;
set ytics ('0.0' 0.0, '4.5' 0.0000000045, '9.0' 0.000000009) font 'Times,30; 
set xlabel '{/Symbol-Oblique a {/Times (}\264} 10^{-4})' font 'Times,32'
set xrange [0.0:0.0009]; 
set xtics ('0.0' 0.0, '4.5' 0.00045, '9.0' 0.0009) font 'Times,30;
#set xtics 0,4.5,9 format '%.1f'
set ylabel '{/Symbol-Oblique b {/Times (}\264} 10^{-9})' font 'Times,32pt'
set ylabel offset -2,0
set xlabel offset 0,-0.6
set cblabel offset 1.1,0
set ytics offset 0.5,0
set xtics offset 0,0.-0.4
set cbrange [0.0:0.7]
set cbtics 0.14 font 'Times,30; 
set cblabel 'I_{h_{/Times max}}' font 'Times Italic,33'

set palette defined ( 0 0.05 0.05 0.2, 0.1 0 0 1, 0.3 0.05 0.9 0.4,\
     0.5 0.9 0.9 0, 0.7 1 0.6471 0, 0.8 1 0 0, 0.9 0.94 0.195 0.195,\
     1 1 0.8 0.8 )
#set palette maxcolors 5
#set palette rgbformulae 22,13,-31
#set palette rgbformulae 33,13,10
#set palette rgbformulae 30,31,32
#set palette defined (-0.04 "blue",0.00 "green", 0.04 "red")
set pm3d;
set pm3d map;
# set size square; # espaço entre os lados
unset surface;

#set title '{/Symbol b}=0.0000000023, {/Symbol a}_0=0.0000535, {/Symbol a}_1=0.0'

#set multiplot layout 1,1 margins 0.17,0.75,0.21,0.99 spacing 0.1
set lmargin at screen 0.099
set rmargin at screen 0.835
set tmargin at screen 0.96
set bmargin at screen 0.17

splot 'alphaXbeta_Ih.dat' using 1:2:3 t"" w l,
#splot 'alphaXbeta_Ih.dat' using 1:2:4 t"" w l,
#plot 'alfaXbeta_max.dat' w image t''
#plot 'alphaXbeta1.dat' w image t''
########################
unset multiplot
q
