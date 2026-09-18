int gcd(int n1, int n2) {
    
    if(n1==0){
        return n2;
    }else if(n2==0){
        return n1; //debemos cambiar return n2 por return n1, xa que o gcd de dous números, sendo un destes 0 non pode ser 0
    }
   
    
    n1 = ( n1 > 0) ? n1 : -n1; //debemos cambiar n1 = ( n1 > 0) ? n1 : n1 por n1 = ( n1 > 0) ? n1 : -n1 xa que n1 debe convertirse no seu valor absoluto se é negativo
    n2 = ( n2 > 0) ? n2 : -n2;

    while(n1!=n2){
        if(n1 > n2)
            n1 -= n2;
        else
            n2 -= n1;
    }
    return n1;
}

