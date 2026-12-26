import sys,zlib
d=open(sys.argv[1],"rb").read();open(sys.argv[2],"wb").write(len(d).to_bytes(4,"little")+zlib.compress(d,9))
