# finds code that has fallen in behind a // comment
import re,glob
for f in sorted(glob.glob('main/*.[ch]')):
    for n,l in enumerate(open(f,encoding='utf8'),1):
        if f.endswith('world.h'):continue
        m=re.sub(r'"(?:[^"\\]|\\.)*"','""',l);i=m.find('//')
        if i>=0 and re.search(r'[;{}]|\bcase\b.*:|\w_\(',m[i+2:]):print('CODE IN A COMMENT?',f,n,m[i:i+110].strip())
