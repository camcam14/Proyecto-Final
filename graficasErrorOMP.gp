I_ref = 2.92765

set terminal pdfcairo enhanced color size 14cm,9.5cm font "Arial,11"
set encoding utf8
set output "error_paralelizacion.pdf"

set grid linetype 3 linewidth 0.8 linecolor rgb "#CCCCCC"
set border linewidth 1.0 linecolor rgb "#333333"
set xtics nomirror 1,1,11
set ytics nomirror
set bmargin 4.5
set lmargin 9
set rmargin 3

set title "Error Relativo vs Número de Hilos" font "Arial,13"
set xlabel "Número de Hilos" font "Arial,11"
set ylabel "Error relativo (%)" font "Arial,11"
set yrange [0:0.5]
set key right top box linetype 1 linecolor rgb "#DDDDDD" opaque

plot "datosError.dat" using 1:(100.0 * abs($3 - I_ref) / I_ref) \
        with linespoints pointtype 7 pointsize 1.3 linewidth 2.2 linecolor rgb "#8E24AA" \
        title "Error relativo respecto al valor real"

set output
