rm -rf result
mkdir result
echo "N,h,C_norm,L2_norm,Prec_time,Iter_time" > result/result.csv
for N in 20 40 80 120 160 200 248 512 1024
do
    echo "Расчет для сетки N = $N"
    ./build/solver $N
done