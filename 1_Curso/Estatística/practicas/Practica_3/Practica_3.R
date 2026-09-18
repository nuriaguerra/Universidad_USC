## EXERCICIO 1

#Buscar a carpeta e establecela como directorio de traballo

dat = read.table("DatosGapminder.csv", header= TRUE, sep=",", dec = ".")
#para cubrir isto debemos visualizar o arquivo, se ten cabeceira, cal é o elemento que separa, e cal é o que marca os decimais

head (dat) #para comprobar que lo estamos haciendo correctamente
dim(dat) #da el numero de filas y de columnas

#Apartado a)

#PCs é unha variable cuantitativa continua, para iso podemos facer un histograma ou un diagrama de caixa

hist(dat$PCs)
#Variable asimétrica, hai unha clara tendencia a valores entre [0, 10], e o resto é bastante uniforme

boxplot(dat$PCs)

#Apartado b)

#se facemos var é a cuasivarianza

n=length(dat$PCs); n #é coherente o resultado xa que son o numero de filas 
var (dat$PCs) * ((n-1)/n) #varianza mostral
sqrt(var (dat$PCs) * ((n-1)/n)) #desviacion tipica mostral
sd (dat$PCs) * sqrt((n-1)/n) #sabemos que sd é a cuasidesviacion tipica e adaptalo á desviacion tipica mostral

#Apartado c)

quantile(dat$PCs, probs= c(0.3,0.6,0.9)) #utilizamos c para facer un vector e concatenar

#Apartado d)

#tipificamos, para iso debemos restarlle a media (polo que a media sería 0) e dividir entre a desviacion típica (desta forma a varianza pasa a ser 1)

med=mean(dat$PCs); med
desv= sd (dat$PCs) * sqrt((n-1)/n); desv
PCs_tip= (dat$PCs-med)/desv #vector dos novos valores tipificados
mean(PCs_tip) #é moi pequeno que aproximadamente é 0
sd(PCs_tip) #é practicamente 1 pero é a cuasidesviacion tipica
sd(PCs_tip) * sqrt((n-1)/n) #agora é exactaemnte 1 porque é a desviacion tipica 


#Apartado e)

#GDP é unha variable cuantitativa continua, para iso podemos facer un histograma ou un diagrama de caixa

hist(dat$GDP)
boxplot(dat$GDP) #asimetría bastante notoria, con valores atipicos

sort (dat$GDP) #deste xeito os 5 mais altos son os valores atipicos, pero se queremos saber a que paises pertencen, para iso debemos mirar a que fila pertence cada valor
val_atip=sort (dat$GDP)[173:177] #quero unicamente os 5 ultimos valores e non toda a lista
pos= which(dat$GDP%in%val_atip) #a cada valor vai mirar se pertence aos valores atipicos, pero isto devolve T ou F, para que devolva as posicions engadimos, which
dat$Paises[pos]

var (dat$GDP) * ((n-1)/n)
sqrt(var (dat$GDP) * ((n-1)/n))

quantile(dat$GDP, probs= c(0.3, 0.6,0.9))

GDP_tip= (dat$GDP-mean(dat$GDP))/ (sqrt(var (dat$GDP) * ((n-1)/n)))
mean(GDP_tip)
sd(PCs_tipp) * sqrt((n-1)/n)

##EXERCICO 2

y=dat$GDP #variable resposta ou dependiente
x=dat$PCs #variable explicativa ou independente

#Apartado a)

plot(x,y, main="Diagrama de dispersion", xlab="PCs", ylab="PIB", pch =16, cex =1.2)

#Apartado b)

cov(x,y) #Como o signo é positivo a relación é directa (a nivel cuantitativo é imposible sacar informacion porque fan falta as unidades)
cor(x,y)
#correlacion pode ser alta (moi proximo a 1), ou baixa (moi proximo a 0), se está por encima de 0,68 é alta
#relacion directa (signo positivo e bastanta forte pola correlacion de 0.77 (proximo a 1))

#Apartado c)

mod=lm (y~x) #A función lm permite estimar un método de regresión lineal. 
mod #Isto danos os valores axustados da recta de regresión, por mínimos cadrados
#y= -3032.6 + 446.6  *x

abline(mod, col=2, lwd=2) #abline é para pintar rectas sobre un grafico
?abline

#Apartado d)

summary(mod) #Para poder mirar cal é o coeficiente de determinación
#Multiple R-squared: R^2 = 0.5988
#É o cadrado do coeficiente de correlación lineal, e se toma valores próximos a 1 é indicativo de un bo axuste

#Apartado e)

res=mod$residuals; res 
plot(x, res, pch=16, cex=1.2) #Repesentamos os residuos
abline(h=0) #Para ter unha horizontal no 0

#Apartado f)

#substituir o valor de x dado na recta y= -3032.6 + 446.6  *x
#se o valor que queremos calcular é menor ca o menor valor ou maior ca o maior valor dado, non podemos calcular a predicion

summary(x) #para calcular o rango onde podemos traballar, 5, 25, 75 estan no rango polo que podemos facer predicions
predict(mod, newdata= data.frame(x=c(5,25,75))) #no data.frame debe ter o nome que lle adxudicamos ao que vai despois da virguala lm (y~x)

#Non pode haber un Producto interior bruto negativo, como é o caso de -799.7502 (indicativo de que estamos facéndoo mediante unha recta, que non se debería facer)

#Apartado g)

UE=c("Austria", "Belgium", "Bulgaria", "Croatia", "Republic of Cyprus",
     "Czech Republic", "Denmark", "Estonia", "Finland", "France", "Germany",
     "Greece", "Hungary", "Ireland", "Italy", "Latvia", "Lithuania",
     "Luxembourg", "Malta", "Netherlands", "Poland", "Portugal", "Romania",
     "Slovakia", "Slovenia", "Spain", "Sweden")

#Miramos que posicions ocupan os paises e quedarnos con eses datos
filas= which (dat$Paises%in%UE); filas
datUE= dat[filas, ] #queremos todas as columnas por iso non hai nada despois da coma
dim(datUE)
head(datUE)

setdiff(UE, dat$Paises) #Paises da UE que non están na bbdd orixinal
plot(datUE$PCs, datUe$GDP, pch=16, cex=1.2)
mod2=lm(datUe$GDP~datUE$PCs); mod2
abline(mod2, lwd=2, col=2)

#Non se pode facer a predicion, porque ao poñer o nome da explicativa como data.frame da erro
predict(mod2, newdata= data.frame(datUE$PCs=c(5,25,75))) #da erro

xx=datUE$PCs
mod22=lm(datUE$GDP~xx)
predict(mod22, newdata= data.frame(xx=c(5,25,75))) #así é correcto, sen embargo 5 e 25 non pertencen ao rango de PCs, polo que habería que quitalo e facer a prediccion con 75 unicamente


##EXERCICO 3  

library(MASS)
head(geyser)

x1=geyser$duration #variable explicativa
y1=geyser$waiting #Porque é a variable resposta

#Apartado a)
plot(x1, y1, main="Diagrama de dispersion", xlab="Waiting", ylab="Duracion", pch =16, cex =1.2)

#Apartado b)
cov(x1,y1)
cor(x1,y1) #correlacion inversa por ter signo negativo, e é medianamente forte

#Apartado c)

mod1=lm (y1~x1)
mod1
#y= 99.31 + -7.80*x

abline(mod1, col=2, lwd=2)

#Apartado d)

summary(mod1)
#R^2=0.4155, por ser proximo a 0, el coeficiente de determinacion é baixo

#Apartado e)

res1=mod1$residuals; res1 
plot(x1, res1, pch=16, cex=1.2)
abline(h=0)

#Apartado f)
summary (x)
#podemos facer predicions en 2.3 e 4.3, pero non en 7 por non pertencer ao rango
predict(mod1, newdata= data.frame(x1=c(2.3,4.3)))

        