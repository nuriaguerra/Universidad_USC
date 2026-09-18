#Directorio de traballo
setwd("~/1º/Estatística/Practica_1")

#Operacións aritméticas
2^3
2**3

#Tipos de datos en R
##Tipo numeric (múmeros enteiros ou reais)
3
class(3)
##Tipo caracter (texto)
"abcd"
class("abcd") #para saber o tipo do que está entre parenteses
##Tipo loxico (verdadeiro ou falso)
TRUE
FALSE

#Asignación
x=3
y<-5 #esta é unha forma de adxudicarlle a y o valor 5 sen empregar o =
#X se utilizamos a mesma letra pero en maiúscula, o programa non distingue que son a mesma letra

x_3 =6
x.3=8 #duas formas para representar os subíndices


#EXERCICIO 1
#Apartado a)

t=c(0,0.25,0.5,0.75) #A coma serve para separar datos, mentres que o punto é para os decimais
t #c() é o comando para a concatenación numérica, deste xeito pódense crear vectores

t1=seq(from=0, to=0.75,len=4);t1 #seq é de secuencia, que ten 3 argumentos, dende, ata, e con que lonxitude debe ter (sabendo que teñen a mesma distancia)
#o uso do ; implica salto de liña, polo que hai dúas liñas de código nunha

t2=seq(0,0.75, by=0.25);t2 #dende onde partimos, ata onde chegamos e canto mide a distancia entre un e outro

?seq #deste xeito podemos acceder á axuda da función, e poder ver que fai e como se pode expresar

length(t) #lonxitude do vector
sort(t) #ordenar de menor a maior
sort(t,decreasing = TRUE) #ordenar de maior a menor

t^2 #deste xeito elevamos ao cadrado todos os elementos de t
sum(t^2) #suma os elementos do vector ou matriz
sin(2*pi*t)
#acceso a posición do vector (sabendo que a primeira posición do vector empeza en 1)
t[2]
t[-3] #todo o vector salvo o da posición 3
t[-c(3,4)] #porque queremos quitar un vector de posicións, creamos un vector c(3,4) e non queremos que o vector resultante o posua
t>0.2 #devolverá verdadeiro ou falso nas posicións dos valores do vector que o cumplan ou non
t[t>0.2] #devolve os valores que cumplen o que hai entre os corchetes
which (t>0.2) #devolve as posicións nas que se cumple o que hai entre parénteses
sqrt(t)


#Apartado b)
esp=c(83.2,82.5,83,83.4,82.4,81.4,81.4,81.8,81.6)
sum(esp)/length(esp)
med=mean(esp) #para saber a media
debaixo=esp[esp<med]
debaixo
which(esp<med)

enriba=esp[esp>med]
enriba
which(esp>med)

#Apartado c)
#R rellena por columnas, se queremos que nos faga unha matriz que conte do 1 ao 16 por filas debemos empregar un novo comando ou teclealo todo
f1=1:4
f2=5:8
f3=9:12
f4=13:16

A=rbind(f1,f2,f3,f4);A #rbind e cbind que enlazan vectores por filas ou por columnas para construir unha matriz.

c1=c(1,5,9,13)
c2=c(2,6,10,14)
c3=c(3,7,11,15)
c4=c(4,8,12,16)
cbind(c1,c2,c3,c4)

matrix(1:16,nrow=4,ncol=4,byrow=TRUE) #Para que coloque os elementos por filas en lugar de por columnas

B=matrix(1:16,nrow=4,ncol=4);B #De normal, en R as matrices son colocadas por columnas e non por filas

#acceso a elementos da matriz
A[7] #accedemos ao septimo elemento mirando por columnas
A[2,3] #dámoslle en que fila está e en que columna
A[2:4, c(3,4)] #quero que me colla unha nova matriz a partir da dada, da fila 2 á 4, e sen as columnas 3 e 4

#operacións con matrices
A+B
A-B
A*B #produto de elemento a elemento
C = A%*%B;C #produto matricial

det(C) #para calcular o determinante (que resulta ser moi pequeno, e practicamente 0)
solve(C) #calculo da inversa, que non existe por ser o determinante nulo (ou practicamente)

autoval =eigen(C)$values #calculo dos autovalores
sum(autoval) #suma dos autovalores
sum(diag(C)) #suma dos elementos da diagonal, diag é a diagonal da matriz C
prod(autoval) #producto dos autovalores

#EXECICIO 2

lista =list(nomes=c("Juan","Josefina"), fillos=3, idade=c(16,11,4), enquisa=matrix(c(8,3,7,5,5,10,4,7,4,7),nrow=5, ncol=2, byrow=T)) #T é o mesmo ca TRUE
lista
lista$idade #para acceder a eses datos da lista
lista[[3]] #outra opcion para acceder a eses datos

#EXERCICIO 3

datos=data.frame(hec=c(0.8,1.1,0.6,3.2,1.4,2.1,1.5,0.2,1,6.1), ocupacion =c(1200,650,1060,235,1300,300,750,150,440,500))
datos
class(datos)

plot(datos$hec, datos$ocupacion, 
     main="Diagrama de dispersión", 
     xlab = "Hectarias", 
     ylab = "Ocupación",
     pch=16,
     col="purple") #para realizar unha gráfica, primeiro vai o valor da x e logo o valor da y
#en lugar de poñer a cor en ingles pódese poñer o valor da cor en hexadecimal

datos$zona=c(1,1,1,2,3,2,3,3,3,2)
datos

plot(datos$hec, datos$ocupacion, 
     main="Diagrama de dispersión", 
     xlab = "Hectarias", 
     ylab = "Ocupación",
     pch=16,
     col=datos$zona) #pon unha cor dependendo do valor da zona, se teñen o mesmo valor teñen a mesma cor
#Con pch indicamos como queremos sinalar os puntos (circulos sólido, oco, triangulos...)


#EXERCICO 4

letters
letras=function(){
  aux=sample(letters, size=5, replace=T)
}
#para crear unha función nova empregamos function, e sample para que sexa aleatorio e letters son as letras en ingles

set.seed(1234) #deste xeito xa non son letras tan aleatorias
sample(letters, size=5, replace=T)

letras=function(){
  aux=sample(letters, size=5, replace=T)
  res=paste(aux,collapse = "")
  return(res)
}
letras() #deste xeito vainos dar 5 letras

letras=function(n){
  aux=sample(letters, size=n, replace=T)
  res=paste(aux,collapse = "") #paste é para xuntar unha secuencia de caracteres mediante collapse neste caso
  return(res)
}
letras(34) #deste modo danos 34 letras

#EXERCICIO 5

install.packages("LearningStats") #instalar o paquete (unha vez por ordenador)
library(LearningStats) #para que o paquete poida funcionar, ou ver se está instalado

#EXERCICO 6

dat=read.table ("ige.csv", header=T, sep=",", dec=".") #read.table permite ler arquivos en csv e txt
dat
head(dat) #ensinanos as primeiras filas do data.frame
