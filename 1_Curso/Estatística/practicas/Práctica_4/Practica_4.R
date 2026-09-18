##EXERCICIO 1

#X =“número de caras en 3 lanzamientos de una moneda”
#espazo mostral= {ccc, c++, +c+, ++c, cc++, c+c, +cc, +++}

# xi  0     1     2     3
# pi  1/8   3/8   3/8   1/8

x = 0:3
px= c(1/8, 3/8, 3/8, 1/8) #masa de probabilidade
plot (x, px, type ="h", lwd =3,
      xlab= "Número de caras",
      ylab= "Probabilidades",
       main ="Función de masa de probabilidade") #con type="h" fanse liñas en lugar de puntos

Fx=cumsum(px); Fx #deste xeito, con cumsum, facemos a suma das acumuladas que coincide coa función de distribución
plot(x, Fx)

#o comando segment ten 4 argumentos: x_0, y_0, x_1, y_; sendo (x_0, y_0) as coordenadas do primeiro punto, e (x_1, y_1) as coordenadas do último punto
#o segundo e cuarto argumento son as alturas, o que ven sendo y
segments (0:4, c(Fx,1), 1:5, c(Fx,1)) #permite engadir segmentos nunha gráfica

#Anexo:
plot(x, Fx, xlim=c(-1, 5), ylim=c(0,1)) #xlim e ylim sirven para ver esos valores na gráfica
segments (-1, 0, 0, 0)
segments (3, 1, 5, 1)
segments (0:4, c(Fx,1), 1:5, c(Fx,1))


##EXERCICIO 2

#xi   1     5     30
#pi   0,5   0,45  0,05

#X="retorno" (variable discreta)

x= c(1,5,30)
px=c(0.5, 0.45, 0.05)

media=sum (x*px); media #non podemos utilizar mean porque é unha variable discreta
#Non é un xogo xusto posto que retorna menos do que se invirte

weighted.mean(x, px) #é unha forma de facer a media ponderada para variables discretas

#Ganancia, Y=X-5
y=x-5

#Varianza: Var[x] = E[x^2] - E[x]^2

med=sum(y*px); med #porque a variable y ten as mesmas propiedades que a variable x; E[x]^2
e2= sum(y^2*px); e2 # E[x^2]
varianza= e2 - med^2; varianza
sqrt(varianza) #desviación tipica


##EXERCICIO 3

#A gráfica é unha parábola aberta cara abaixo
#para que sexa unha función de densidade, a integral de -infinito a infinito ten que ser 1, e a imaxe ten que ser positiva
#f >= 0, polo que k >=0

fdens = function (x) {3/4 *(1-x^2)} #para isto debemos calcular k a mano haciendo la integral.
Fdist = function (x) {-x^3 /4 + 3/4 *x + 1/2}

par (mfrow= c(1,2)) #dividimos en 2 a ventana gráfica
x= seq(-1, 1, len=100) #represéntase unha secuencia de puntos arbitrarios no intervalo
plot(x, fdens(x), type="l") #con type="l", os puntos convértense en liña
plot(x, Fdist(x), type="l")
par (mfrow = c(1,1)) #devolvemos a ventana grafica como antes, sen division

#moda=0.0 (é o máximo da gráfica de densidade, que está á esquerda)

#P(-0.5 ≤ X ≤ 1)
integrate (fdens, lower=-0.5, upper =1)

#P(-0.5 ≤ X ≤ 1) = P(X ≤ 1) - P(X < -0.5)

Fdist(1)- Fdist (-0.5) #é a función de distribución en 1 menos a función de distribución en -0.5


##EXERCICIO 4

#a) Calcula la probabilidad de que P(X = 1), con X ∈ Bi(4, 0.75).
#P(Bi(4, 0.75)=1)
dbinom(1, size=4, prob=0.75)

#b) Genera 5 valores de una Bi(6, 0.3).
rbinom(5, size=6, prob =0.3)

#c) Calcula la probabilidad de que P(X ≤ 4), con X ∈ Bi(6, 0.3).
#P(Bi(6, 0.3) ≤4)
pbinom(4, size =6, prob =0.3)

#d) Calcula la probabilidad de que P(3 ≤ X ≤ 5), con X ∈ Bi(6, 0.3).
#P(3 ≤ Bi (6, 0.3) ≤ 5)
sum (dbinom(3:5, size=6, prob=0.3))
pbinom(5, size=6, prob=0.3) - pbinom(2, size=6, prob=0.3) #ponse 2 porque sería un menor estricto xa que queremos coller o 3

#e) Genera 4 valores de una BN(8, 0.4).
rnbinom(4, size=8, prob=0.4)

#f ) Si la probabilidad de éxito es 0.65, calcula la probabilidad de tener 3 fracasos antes del primer éxito. ¿Cuál es la probabilidad de tener 3, 2, 1 o ningún fracaso antes del primer éxito?
#non existe un comado para a xeométrica, podémola pensar coma unha binomial negativa cun único éxito
#P(BN(1, 0.65)=3)
dnbinom(3, size=1, prob =0.65) #probabilidade de que haxa 3 fracasos antes do primeiro éxito
dnbinom(2, size=1, prob =0.65) #P(BN(1, 0.65)=2)
dnbinom(1, size=1, prob =0.65)
dnbinom(0, size=1, prob =0.65)

#g) Dibuja la función de masa de probabilidad y la función de distribución de una Pois(1).
#[0, infinito], pero eleximos un punto arbitrario para tomar o infinito, e deliveramos se será necesario cambiar de numero

x=0:10 #collemos unha secuencia de números arbitrarios
px=dpois(x, lambda=1); px #faise a función de masa de probabilidade
sum(px)
plot(x, px, type="h", lwd=3)

#Función de distribución
Fx=cumsum(px)
plot(x, Fx, type="s") #utlizamos "s" para que vaia facendo escalóns

#h) Compara la distribución anterior con la de una Bi(100, 0.01).
z=0:100 #vai dende 0 a 100
pz1=dpois(z, lambda=1)
Fz1=cumsum(pz1)

pz2=dbinom(z, size=100, prob=0.01)
Fz2=cumsum(pz2)

par(mfrow=c(1,2))
plot(z, Fz1, type="s", main="Pois(1)")
plot (z, Fz2, type ="s", main="Bi (100, 0.01" )
par(mfrow=c(1,1))

par(mfrow=c(1,2))
plot(z, Fz1, type="s", main="Pois(1)", xlim = c(0,10)) #o mesmo de arriba pero poñendo un límite para ver mellor os escalóns
plot (z, Fz2, type ="s", main="Bi (100, 0.01", xlim = c(0,10))
par(mfrow=c(1,1))

#Anexo:

#X discreta               X binomial
#f masa (d----)           dbinom
#f distrib (p----)        pbinom
#f cuantil (q----)        qbinom
#f aleatorio (r----)      rbinom        xera valores aleatorios


##EXERCICIO 5

#a) Generamos 15 valores de X ∈ U(3, 4).
runif (10, min=3, max=4)

#b) Dibuja la función de distribución y la función de densidad de una U(3, 4).
x=seq(3, 4, by=0.01) #secuencia entre os valores minimo e maximo espaciados por 0.01
dist=punif(x, min=3, max=4)
dens=dunif(x, min=3, max=4)
par(mfrow=c(1,2))
plot(x, dist, main="Función de distribución", type='l')
plot(x, dens, main="Función de densidade", type='l')
par(mfrow=c(1,1))

#c) Calcula la probabilidad de que una N(160, 100) tome valores menores de 150. ¿Y valores menores que su media?
#P(N(160, 100) < 150) #é unha función de distribución polo que empregamos p
pnorm(150, mean=160, sd =10)
pnorm(160, mean=160, sd =10) #valores menores ca súa media

#d) Genera 100 valores de una N(1, 4) y dibuja la densidad de dicha variable.
rnorm(100, mean=1, sd=2) #sd é a raiz de catro
x=seq(-14, 17, by=0.01)
dens=dnorm(x, mean=1, sd=sqrt(4))
plot(x, dens, main="Función de densidade", type='l')

#e) Dibuja las densidades de N(0, 1), N(5, 1) y N(0, 4).
######(mu - 4 *sigma, mu + 4 *sigma)
#N(0, 1)= (-4, 4)
#N(5, 1) = (1, 9) 
#N(0, 4) = (-8, 8)      polo que definiremos a normal como (-8, 9)

x = seq(-8, 9, by =0.01)
f1 = dnorm(x, mean=0, sd =1)
f2 = dnorm(x, mean=5, sd =1)
f3 = dnorm(x, mean=0, sd =2)
plot(x, f1, type="l", lwd=2)
lines(x, f2, col=2, lwd=2) #engádense á función plot as liñas de f2 e de f3 en distintas cores
lines(x, f3, col=3, lwd=2)
legend("topleft", legen=c("N(0,1", "N(5,1)", "N(0, 2^2)"), lwd =2, col=c(1,2,3), bty ="n") #con bty="n" non se pinta a liña da caixa da lenda

#f) ¿En qué punto la distribución de una N(0, 1) acumula el 50% de la probabilidad? ¿En qué punto acumula una N(0, 1) el 5% de la probabilidad? ¿Por debajo de qué punto en una N(160, 64) están el 80% de los valores?
qnorm(0.5, mean=0, sd =1) #pídenos o cuantil que deixa por debaixo o 50%
qnorm(0.05, mean=0, sd =1)
qnorm(0.8, mean=160, sd=sqrt(64))

#g) Dibuja la masa de probabilidad de una Bi(40, 0.25). Sobre ésta, dibuja la curva de densidad de N(40 · 0.25, 40 · 0.25 · (1 − 0.25)).

xbinom=rbinom(500, size=40, prob = 0.25) #creamos unha mostra aleatoria de 500 numeros
barplot(table(xbinom)/length(xbinom), main="Diagrama de barras") #diagrama de barras por ser a binomial discreta, para representar a masa de probabilidade

rmean=40*0.25 #media da normal da que vamos facer a curva de densidade
rvar=40*0.25*(1-0.25) #varianza
x=seq(0,40, by=0.01)
d=dnorm(x, mean=rmean, sd=sqrt(rvar))
lines(x, d, col=2, lwd=2) #facemos a liña da normal por encima do diagrama de barras

#Ejercicio 6. Buscando distribuciones en los datos. Carga el archivo de datos del iris de
#Fisher, data(iris), y analiza la distribución de la anchura del sépalo. ¿Podríamos suponer
#que estos datos proceden de una distribución normal?

data(iris) #cargamos o arquivo de datos
head(iris) #visualizamos un anaco do arquivo
class(iris) #obtemos o tipo dos que son os datos, neste caso data.frame
names(iris) #categorías das que está composta o data.frame
dato=iris$Sepal.Width #anchura do sépalo

hist(dato, main="Histograma da anchura dos sépalos", xlab="Ancho dos Sépalos", ylab="Densidade", freq=F)
med=mean(dato) #calculamos a media dos datos
vari=var(dato)*(length(dato)-1)/length(dato) #varianza dos datos

x=seq(0,6, by=0.01)
dens=dnorm(x, mean=med, sd=sqrt(vari))
lines(x, dens, col=2, lwd=2) #lwd é para a anchura da liña que se debuxa
lines (density(dato), col=4, lwd=2) #debúxase a densidade dos datos sen supoñer que sigue unha normal para poder comparar 


#Ejercicio 7. Sigue las pistas.
#a) La probabilidad de que una Bi(5, 0.6) valga 3 es A.
A=dbinom(3, size=5, prob=0.6); A

#b) La probabilidad de que una BN(10, 2A) sea menor o igual que 5 es B.
B=pnbinom(5, size = 10, prob = 2*A);B 

#c) Fijamos la semilla set.seed(5). Generamos 15 valores de una Pois(2B) y nos quedamos con el del noveno lugar (que será C).
set.seed(5) #plantamos unha semente para xerar números aleatorios
valores=rpois(15, lambda = 2*B)
C=valores[9]; C #collemos o noveno valor, que é o que nos interesa

#d) Si tenemos una N(C, 2C), calculamos la probabilidad de que valga menos o igual que C − 0.5, y obtenemos D.
D=pnorm(C-0.5, mean = C, sd=sqrt(2*C)); D

#e) La probabilidad de que una Ge(2D) valga entre 1 y 3 (ambos incluidos) será E.
E=pgeom(3, prob=2*D) - pgeom(0, prob = 2*D); E

#f ) La probabilidad de que una Exp(E) sea menor que 10 será F.
F= pexp(10, rate=E);F

#g) La media de una Γ(5, F) será G.
G=5/F; G #porque a media dunha gamma é mu=p/lambda e sigma^2=p/lambda^2

#h) La parte entera (floor(·)) de G más 1 son las unidades del premio.
unid=floor(G); unid #cóllese a parte enteira de G
premio=unid+1; premio
