bool isPalindrome(int x) {
    int r, s = 0;
    int orig = x;
    if(x < 0)
    { 
    return false;
    }
    while(x!=0)
    {
        r = x%10;
         if (s > (INT_MAX - r) / 10)
            return false;
        s = (s*10)+r;
        x = x/10;
    }
    if(orig==s)
    return true;
    else
    return false;
}