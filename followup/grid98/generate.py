from sys import argv
rows = '000 110 160 010 060 212 265 433 444 531 546'
if __name__=='__main__':
    if len(argv)>1:rows=argv[1]
    alpha=[1,2,4,3,6,7,5]
    for s in rows.split():
        x,y,c=map(int,s)
        print(''.join(str(alpha[(x*i+y*j+c*t)%7]) for t in range(2) for i in range(7) for j in range(7)))
