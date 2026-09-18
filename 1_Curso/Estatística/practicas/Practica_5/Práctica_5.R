###Exercicio 1

ns=500 #numero de mostras que queremos xenerar
n =10 #tamaño mostral
mu =5; sigma=1

x=matrix(rnorm(n*ns, mean=mu, sd=sigma), nrow=n, ncol=ns) #As matrices en R énchense por columnas se non se indica o contrario
#xeración aleatoria de números que sigan unha N(5,1)

media=apply (x, 2, mean) #a media de cada columna
sc=apply(x, 2, sd) #o número 1 fai por filas e o 2 fai por columnas
est=(media-mu)/(sc/sqrt(n)) #calculamos o estatístico ca ecuación dada no enunciado

hist(est, freq=F, ylim=c(0, 0.4)) #semella ter unha distribución de campana que sigue unha distribución t de Student de grao 9
#con y lim poñemos un límite en Y, que vaia de 0 a 0.4
lines(density(est), col=2, lwd=2) #debuxamos unha liña vermella que amosa a campana da densidade do estatístico

#distribución da media mostral, cando a varianza poboacional non é coñecida

ns=500
n=c(10,20,100,500) #empregamos o vector dado en lugar de empregar un só
mu =5; sigma=1

par(mfrow=c(2,2))
for (i in 1: length(n)){ #que faga con cada elemento de este novo n, que vaia de 1 ata a lonxitude de n
  x=matrix(rnorm(n[i]*ns, mean=mu, sd=sigma), nrow=n[i], ncol=ns)
  media=apply (x, 2, mean)
  sc=apply(x, 2, sd)
  est=(media-mu)/(sc/sqrt(n[i])) #faise o estatístico de cada tamaño mostral
  
  hist(est, freq=F, ylim=c(0, 0.4))
  lines(density(est), col=2, lwd=2)
  
  #Ata aquí remataría a resolución do esxercicio, pero podemos facer a t de Student para comparar
  
  xseq=seq(min(est), max(est), len=1000) #que vaia do valor mais pequeno, ata o valor mais grande e que teña unha lonxitude de 1000
  lines(xseq, dt(xseq, df=n[i]-1), lwd=2, col=4) #A liña azul é a densidade teórica
  #dt é a distribución de densidade dunha t de student, con n-1 graos de liberdade
  
  
}
par(mfrow=c(1,1))


###Exercicio 2

#X="Tempo de resposta"(mseg), X pertence a N(mu,  sigma), ambas desconocidas
#IC (mu) a un nivel do 92%
#(-X -/+ tn-1, 1-alpha/2 · Sc/sqrt(n)) con 1- alpha =0.92

library (LearningStats)
x=c(12.5, 13.2, 11.8, 12.9, 13.5, 12.2, 11.9, 12.7, 13.1, 12.4) #mostra
Mean.CI(x, conf.level=0.92) #intervalo de confianza da media
#pasamos o nivel de confianza, que non pode estar en porcentaxe

#Sample mean: 12.62 units (X barra, a media)
#92% confidence interval for the mean of a Normal population with unknown variance  (non sabemos sigma)
#(bar.X - tₙ₋₁,₁₋α̸₂*Sc/√n  ,  bar.X + tₙ₋₁,₁₋α̸₂*Sc/√n      (fórmula do intervalo de confianza)
#(12.26859 , 12.97141) units (extremos do intervalo)


###Exercicio 3

#X_A="tempo de resposta do servidor A" (mseg), X_A pertence N(mu_A, sigma_A)
#X_B="tempo de resposta do servidor B" (mseg), X_B pertence N(mu_B, sigma_B)

nA=15; medA=120; varA=25
nB=12; medB=130; varB=30

help("diffmean.CI")

diffmean.CI(x1=medA, x2=medB, n1=nA, n2=nB, 
            s1=sqrt(varA), s2=sqrt(varB), conf.level = 0.95) #Intervalo de confianza para la diferencia entre la media de dos normales
#bar.X₁-bar.X₂ ∓ tn-1,m-1,₁₋α̸₂∗sqrt(S₁²/n₁ + S₂²/n₂)
#(-14.43138,-5.56862) 


###Exercicio 4

ns=500 #numero de mostras
n=100 
p=0.7

x=matrix(rbinom(ns*n, size=1, prob=p), nrow=n, ncol=ns)
#rbinom (numero de datos (500*100), size=1, prob=0.7)

media=apply(x, 2, mean) #a proporción son os elementos da media
hist(media, freq=F) #con freq=F ten as dimensións correctas
lines(density(media), col=2, lwd=2)

xseq=seq(min(media), max(media), len=1000) #len é aleatorio pero grandes xa que querems unha gran cantidade de puntos no eixo X para que a curva sexa mellor
r=dnorm(xseq, mean=p, sd=sqrt(p*(1-p)/n)) 
lines(xseq, r, lwd=2, col=4)


###Exercicio 5

#X="Estar satisfeito coa app" (valores que pode tomar é si e non) sigue unha distribución de Ber(p)
#non coñecemos p porque só coñecemos a proporción dunha submostra e non da mostra total

n=200 #numero da mostra
exitos=150 #numero de exitos na mostra
#^p= exitos/n
proportion.CI(x=exitos, n=n, conf.level = 0.95) #intervalo de confianza para a proporción da mostra que son exitos

#(hat.p - z₁₋α̸₂*sqrt(hat.p*(1-hat.p)/n)  ,  hat.p + z₁₋α̸₂*sqrt(hat.p*(1-hat.p)/n)
#(0.68999,0.81001)


###Exericio 6

#X="que o intento de acceso sexa sospeitoso"
n1=400; x1=280
n2=350; x2=245 #dúas mostras poboacionais distintas

diffproportion.CI(x1=x1, x2=x2, n1=n1, n2=n2, conf.level = 0.95) #porque queremos o intervalo de confianza da diferencia cas proporcions

#hat.p₁-hat.p₂ ∓ z₁₋α̸₂*sqrt(pw*(1-pw)*(1/n₁+1/n₂)
#(-0.06574 , 0.06574)


###Exercicio 7

mostras=500
n=c(10,20,50,100) #X pertence N(mu, sigma^2)
mu=3; sigma=1/2

par(mfrow=c(2,2)) #dividimos a ventana gráfica en 4
for (i in 1: length(n)){
  x=matrix(rnorm(mostras*n[i], mean=mu, sd=sqrt(sigma)), nrow=n[i], ncol=mostras)
  xvar=apply(x, 2, var) #calculamos a cuasi-varianza de cada mostra
  est=(n[i]-1)*xvar/sigma #calcúlase o estatístico
  hist(est, freq=F, main="Histograma do estatístico", ylim=c(0,0.15))
  
  #comprobar que segue unha distribución chi-cadrado n-1 graos de liberdade
  xseq=seq(min(est), max(est), by=0.01)
  lines(xseq, dchisq(xseq, df=n[i]-1), lwd=2, col=4) #con dchisq faise a función de densidade da chi-cadrado
}
par(mfrow=c(1,1))


###Exercicio 8

#X="tempos de execución dun algoritmo (s)", X pertence N(mu, sigma)
#Estimación puntual da media e varianza, nivel de confanza do 97%
mostra=12 
x=c(2.1, 2.4, 2.0, 2.5, 2.3, 2.2, 2.6, 2.1, 2.3, 2.4, 2.2, 2.5)

Mean.CI(x, conf.level = 0.97) #intervalo de confianza da media
variance.CI(x, conf.level = 0.97) #intervalo de confianza da varianza
#((n-1)S²c/χ²ₙ₋₁,₁₋α̸₂  ,  (n-1)S²c/χ²ₙ₋₁,α̸₂)
#(0.01617,0.11298) units²


###Exercicio 9

#X=500 mostras de tamaño 100, X pertence N(0,1)
#Y= 500 mostras de tamaño 200, Y pertence N(1, 1/4)
mostras1=mostras2=500
n=100; m=200
med1=0; sig1=1; med2=1; sig2=1/4

x=matrix(rnorm(mostras1*n, mean=med1, sd=sqrt(sig1)), nrow=n, ncol=mostras1)
y=matrix(rnorm(mostras2*m, mean=med2, sd=sqrt(sig2)), nrow=m, ncol=mostras2)

xvar=apply(x, 2, var) #calcúlase a cuasi-varianza (S_c^2) por columnas
yvar=apply(y, 2, var)
est=(xvar/sig1)/(yvar/sig2) #calcúlase o estatístico da mostra
hist(est, freq = F, main="Histograma do estatístico")
xseq=seq(min(est), max(est), by=0.01)
lines(xseq, df(xseq, df1=n-1, df2=m-1), lwd=2, col=4) #sigua unha F_n-1, m-1 graos de liberdade


###Exercicio 10

#A="tempo de resposta do algoritmo de búsqueda A (ms)", A pertence N(mu, sigma)
#B="tempo de resposta do algoritmo de búsqueda B (ms)", A pertence N(mu, sigma)
#intervalo de confianza do 99% para cociente de varianzas

A= c(120, 130, 115, 122, 128, 118, 125, 121)
B= c(110, 150, 135, 140, 138, 132, 147, 130, 145, 136)

diffvariance.CI(x1=A, x2=B, conf.level = 0.99) #datos de A e B, mais o nivel de confianza
#((S²c₁/S²c₂)/fₙ₁₋₁,ₙ₂₋₁,₁₋α̸₂  ,  (S²c₁/S²c₂)/fₙ₁₋₁,ₙ₂₋₁,α̸₂)
#(0.02898,1.69888) 


###Exercicio proposto 1

#X=500 mostras de tamaño n pertencentes N(5,1)

mostras=500
n= c(10, 20, 100, 500)
par(mfrow=c(2,2))
for (i in 1:length(n)){
  x=matrix(rnorm(n[i]*mostras, mean=5, sd= 1), nrow = n[i], ncol=mostras)
  med=apply(x, 2, mean) #calcúlase a media de todas as mostras por columnas
  hist(med, freq=F, main="Histograma da media mostral", ylab="Densidade", xlab="media")
  lines(density(med), lwd=2, col=2) #debúxase a densidade da media para poder comparar coa que segue a distribución N(5, 1/n)
  xseq=seq(min(med), max(med), by=0.01)
  lines(xseq, dnorm(xseq, mean = 5, sd=sqrt(1/n[i])), lwd=2, col=3) #distribución coa que imos comparar
}
par(mfrow=c(1,1))


###Exercicio proposto 2

#X="tempo medio semanais que estudantes dedican a desarrollar proxectos de programación"
#X pertenza N(mu, sigma)

n=30 #mostra aleatoria de 30 estudiantes
x=rnorm(30, mean = 12, sd=sqrt(16))
resultado=Mean.CI(x, conf.level = 0.95) #intervalo de confianza da media
#se se coñecera a varianza poboacional habería que especificala como parámetro (sigma=4, desviacion tipica)
resultado$CI