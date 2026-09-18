#!/bin/bash
#SBATCH -n 1 -c 1 -t 08:00:00 --mem=4G
#SBATCH --job-name=jacobi_v4

C=1
CSV="resultados_v4.csv"
echo "version,n,iter,norm2,ciclos" > "$CSV"

for N in 1250 2000 3200; do
    for i in $(seq 1 10); do
        line=$(./v4 $N $C | grep "^v4")
        n=$(echo     "$line" | grep -oP '(?<=n=)\S+' | tr -d ' ,|;')
        iter=$(echo  "$line" | grep -oP '(?<=iter=)\S+' | tr -d ' ,|;')
        norm2=$(echo "$line" | grep -oP '(?<=norm2=)\S+' | tr -d ' ,|;')
        ciclos=$(echo "$line" | grep -oP '(?<=ciclos=)\S+' | tr -d ' ,|;')
        echo "v4,$n,$iter,$norm2,$ciclos" | tee -a "$CSV"
    done
done
