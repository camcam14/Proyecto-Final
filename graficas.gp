T1 = 0.284

set terminal pdfcairo enhanced color size 22cm,10cm font "Arial,11"
set encoding utf8
set output "escalabilidad.pdf"

# Cuadricula punteada suave, bordes y margenes limpios
set grid linetype 3 linewidth 0.8 linecolor rgb "#CCCCCC"
set border linewidth 1.0 linecolor rgb "#333333"
set xtics nomirror (1, 2, 4, 8, 12)
set ytics nomirror
set bmargin 4.5
set lmargin 8
set rmargin 3

set multiplot layout 1,2 spacing 0.10,0.12

# --- Grafica izquierda: Aceleracion (Speedup) ---
set title "Aceleración (Speedup) vs Hilos" font "Arial,13"
set xlabel "Número de Hilos" font "Arial,11"
set ylabel "Speedup (S = T_1 / T_N)" font "Arial,11"
set key left top box linetype 1 linecolor rgb "#DDDDDD" opaque

plot "datos.dat" using 1:(T1/$2) \
        with linespoints pointtype 7 pointsize 1.3 linewidth 2.2 linecolor rgb "#1E88E5" \
        title "Speedup empírico", \
     x with lines dashtype 2 linewidth 2.0 linecolor rgb "#D81B60" \
        title "Speedup ideal"

# --- Grafica derecha: Eficiencia ---
unset yrange
set title "Eficiencia vs Hilos" font "Arial,13"
set xlabel "Número de Hilos" font "Arial,11"
set ylabel "Eficiencia (E = S / N)" font "Arial,11"
set yrange [0:2.0]
set key left bottom box linetype 1 linecolor rgb "#DDDDDD" opaque

plot "datos.dat" using 1:(T1/($2*$1)) \
        with linespoints pointtype 5 pointsize 1.3 linewidth 2.2 linecolor rgb "#1B7837" \
        title "Eficiencia empírica", \
     1.0 with lines dashtype 2 linewidth 2.0 linecolor rgb "#D81B60" \
        title "Eficiencia ideal"

unset multiplot
set output
