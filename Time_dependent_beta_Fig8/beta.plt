reset

set terminal svg size 1000,600
set output 'fig6.svg'

#############
set yrange [0.0000000018:0.000000005]; 
set xrange [0.0:1460]; 
set ytics ('2.3' 0.0000000023, '4.6' 0.0000000046) font 'Times,30;
set xtics ('0.0' 0.0, '365' 365, '730' 730, '1095' 1095, '1460' 1460) font 'Times,30;
#set ylabel '{/Symbol-Oblique b)' font 'Times,32pt'
set xlabel 'days' font 'Times,32'

set ylabel offset -2,0
set xlabel offset 0,-0.6
set ytics offset 0.5,0
set xtics offset 0,0.-0.4

unset surface;

#set multiplot layout 1,1 margins 0.17,0.75,0.21,0.99 spacing 0.1
set lmargin at screen 0.099
set rmargin at screen 0.835
set tmargin at screen 0.96
set bmargin at screen 0.17

plot 'dynamic6.dat' using 1:2 t"" w l,
########################
unset multiplot
q
