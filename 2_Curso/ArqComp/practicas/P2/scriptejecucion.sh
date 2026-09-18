#!/bin/bash
# Uso: ./run.sh <n> [c]

N=${1:?"Uso: $0 <n> [c]"}
C=${2:-1}
CSV="resultados_n${N}_c${C}.csv"

echo "version,n,iter,norm2,ciclos" > "$CSV"

for i in $(seq 1 10); do
    for ver in v1 v2 v3; do
        line=$(./$ver $N $C | grep "^$ver")
        n=$(echo     "$line" | grep -oP '(?<=n=)\S+')
        iter=$(echo  "$line" | grep -oP '(?<=iter=)\S+')
        norm2=$(echo "$line" | grep -oP '(?<=norm2=)\S+')
        ciclos=$(echo "$line" | grep -oP '(?<=ciclos=)\S+')
        echo "$ver,$n,$iter,$norm2,$ciclos" | tee -a "$CSV"
    done
done