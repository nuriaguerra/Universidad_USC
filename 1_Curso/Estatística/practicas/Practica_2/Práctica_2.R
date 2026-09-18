#EXERCICIO 1

mostra =c("b", "b", "mb", "m", "b", "b", "r", "mm",
          "b", "mb", "mb", "r", "b", "m", "b", "mb",
          "mb", "b", "r")

#X = "Grao de satisfación"
#Cualitativa ordinal

class (mostra)
mostraf = factor(mostra,levels = c("mm", "m", "r", "b", "mb")); mostraf
#como a variable así definida é gardada en R como caracter, dado que é unha variable cualitativa ordinal deberemos
#gardalo como tipo factor
#levels é a orde das categorías da nosa variable cualitativa ordinal

#frecuencias absolutas
ni=table(mostraf);ni

#frecuencias relativas
n = length(mostraf); n
fi = ni/n;fi

#frecuencias absolutas acumuladas 
Ni = cumsum(ni); Ni
#cumsum é a suma acumulada

#frecuencias relativas acumuladas
Fi = cumsum(fi); Fi

#Táboa de frecuencias
taboa = cbind(ni, fi, Ni, Fi); taboa
#cbind fai unha taboa con vectores dados colocándoos por columnas

#Representacion grafica (diagrama se barras y diagrama de sectores)
barplot(ni, col = "purple", border="cyan", main="Diagrama de barras", space =2)

pie(ni, main="Diagrama de sectores", col=rainbow(5))

#EXERCICIO 2

install.packages("MASS") #como é unha librería debemos instalala
library(MASS)
head (quine) #abrimos o arquivo quine que se atopa na librería instalada previamente
?quine #abre o ficheiro de axuda, para saber como podemos empregar a función

#Sexo (cualitativa nominal)

#frecuencias absolutas y frecuencias relativas
ni2 = table(quine$Sex) #non podemos por Sex só porque existe como columna dentro de quine
n2= length(quine$Sex)
fi2=ni2/n2
taboa_sex = cbind(ni2, fi2); taboa_sex

#Idade (Cualitativa ordinal, porque está categorizada como F0, F1, F2, F3)

#frecuencias absolutas, relativas, absolutas acumuladas y relativas acumuladas

ni = table(quine$Age)
fi =ni/length(quine$Age)
Ni= cumsum (ni)
Fi= cumsum (fi)
taboa_idade = cbind(ni, fi, Ni, Fi); taboa_idade


#Táboa de continxencia
tab =table (quine$Sex, quine$Age); tab
addmargins(tab) #desta forma engadenos a suma lo sexo e a da idade total

#Representar graficamente os datos de idade (diagrama de barras, con frecuencias absosutas)
barplot(table(quine$Age), col="orange", main ="Diagrama de barras")


#EXERCICIO 3

head(geyser) #porque está cargada na base de datos de MASS

#Duración: cuatitativa continua
#podemos realizar unha representación grafica con diagrama de caixas ou cun diagrama de caixa

hist(geyser$duration) #este histograma é con alturas as frecuencias absolutas
hist(geyser$duration, freq=F, col ="darkgreen", xlab ="Duration (seg)",
     ylab= "Densidade", main ="Histograma", border ="gray")
#con alturas as densidades de frecuencia, ten area 1 (frecuencias relativas)

hist (geyser$duration, freq=4, breaks =6) #breaks =6 fai 6 cortes, que son 7 intervalos

#Diagrama de caixa
boxplot(geyser$duration, main= "Diagrama de caixa", col ="darkblue")

#Medidas características (media, mediana, moda...)

summary(geyser$duration) #aporta o minimo, o maximo, os 3 cuartís e a media para variables cuantitativas
mean(geyser$duration) #para sacar a media
quantile(geyser$duration, probs=c(0.25,0.50,0.75)) #para calcutal os cuartiles
quantile(geyser$duration, probs =0.1) #o primeiro decil
median(geyser$duration) #para calcular a mediana

sc2 = var (geyser$duration) #var= cuasi-varianza, igualdade entre varianza e cuasi-varianza: (n-1)/n *Sc^2 = S^2
n3 = length (geyser$duration)
s2 = ((n3-1)/n3) * sc2 #varianza mostral
sc2; s2

sc= sd(geyser$duration) #cuasi-desviación
s=sqrt ((n3 -1)/n3)*sc #desviación tipica
sc; s
range (geyser$duration)
diff (range(geyser$duration)) #rango da mostra

#EXERCICIO 4

head(quine)
DiasF =quine$Days[quine$Sex =="F"]; DiasF #vou coller uns datos que cumpran unhas certas condicións; dias de absentismo só en mulleres
DiasM =quine$Days[quine$Sex =="M"]; DiasM

#Variable cuantitativa discreta, con moitos valores polo que a trataremos como unha continua
#dividirme a ventana gráfica dunha matriz co noumero de columnas e filas que desexe, para iso empregamos par (mfrow=(row, col))

par(mfrow=c(1,2))
hist(DiasF, freq=F, ylim=c(0, 0.055)) #con ylim poñemos as dúas graficas á mesma altura no eixo, deste modo xa son comparables ambas
hist(DiasM, freq=F, ylim=c(0, 0.055))

par(mfrow =c(1,1)) #para volver a ter unha unica ventana grafica, recomendable volver a poñelo nada mais rematar

boxplot(quine$Days~quine$Sex) #con ~ podemos ter dous diagramas de caixas no mesmo grafico
boxplot(quine$Days~quine$Age)

#medidas características para ambos grupos
summary(DiasF)
summary(DiasM)

#EXERCICIO 5

head(airquality)
vento= airquality$Wind #variable cuantitativa continua
hist(vento)
boxplot(vento)

hist(vento, breaks = 4) #5 intermavos, que son 4 cortes
hist(vento, breaks = 9)
hist(vento, breaks = 14)
hist(vento, breaks = 19)
boxplot(vento)

#datos atípicos, segundo o diagrama de caixa hay atípicos, que son os 3 valores mais grandes

sort(vento) #ordenamos os valores, e os tres mais altos son os atípicos


#EXERCICIO PROPOSTO
#no hace falta instalarlo porque ya lo tenemos

#a) Importa el conjunto de datos mtcars y visualiza las primeras filas.
head(mtcars)

#b) Clasifica las variables del conjunto de datos.

?mtcars
#mpg es una variable cuantitativa continua
#cyl es una variable cuantitativa discreta
#disp es una variable cuantitativa continua
#hp es una variable cuantitativa discreta
#drat es una variable cuantitativa continua
#wt es una variable cuantitativa continua
#qsec es una variable cuantitativa continua
#vs es una variable cualitativa nominal
#am es una variable cualitativa nominal
#gear es una variable cuantitativa discreta
#carb es una variable cuantitativa discreta

#c) Obtén medidas características de las variables con la función summary.
apply(mtcars, 2, summary) #Aplicamos a función summary por columnas aos datos mtcars
# 2 é por columnas, e 1 é por filas

summary(mtcars)

#d) Calcula la media, mediana y moda (si aplica) de la variable mpg (millas por galón).
mean(mtcars$mpg)
median(mtcars$mpg)
sort(mtcars$mpg)
hist(mtcars$mpg) #intervalo modal [15,20)

#e) Calcula la varianza y la desviación estándar de hp (caballos de fuerza).

sc3 = var (mtcars$hp) 
n4 = length (mtcars$hp)
s3 = ((n4-1)/n4) * sc3 #varianza mostral
s3


sc1= sd(mtcars$hp) #cuasi-desviación
s1=sqrt ((n4 -1)/n4)*sc1 #desviación tipica
sc1; s1

#f) Determina los cuartiles de la variable wt (peso del vehículo).
quantile(mtcars$wt, probs=c(0.25,0.50,0.75))

#g) Resume gráficamente la variable mpg.
boxplot(mtcars$mpg)
hist(mtcars$mpg)

#h) Resume gráficamente la variable hp y detecta si hay valores atípicos.
boxplot(mtcars$hp) #tomámolo como continuo porque toma moitos valores
sort(mtcars$hp)
table(mtcars$hp)

#i) Realiza un diagrama de dispersión entre hp y mpg. ¿Qué conclusiones puedes extraer sobre
#la relación entre el consumo de combustible (mpg) y la potencia del motor (hp)?

plot(mtcars$hp, mtcars$mpg, pch=16, xlab ="Cabalos", ylab="Cosunsumo combustible", main ="Diagrama de dispersion")
