import re, json
src=open('/home/claude/strefa/postacie.h',encoding='utf-8').read()
sk={'SK1':(232,190,162),'SK2':(218,168,136),'SK3':(240,204,180),'SK4':(172,118,84),'SK5':(120,82,60)}
for m in re.finditer(r'#define (SK\d) \{(\d+),(\d+),(\d+)\}',src): sk[m.group(1)]=tuple(int(m.group(i)) for i in (2,3,4))
body=src[src.index('static const CharDef CHARS[NCHAR] = {'):]
body=body[:body.index('};')]
rows=re.findall(r'\{ L"([^"]+)",\s*(SK\d|\{[^}]*\}),\s*\{([^}]*)\},\s*\{([^}]*)\},\s*\{[^}]*\},\s*\{[^}]*\},\s*\{[^}]*\},\s*(\w+),\s*(\w+),\s*(\d+),(\d+),(\d+),\s*(\w+),\s*(\w+),\s*(\d+),(\d+)(?:,\s*(\d+))?\s*\}',body)
out=[]
for r in rows:
    skin=sk.get(r[1]) or tuple(int(x) for x in r[1].strip('{}').split(','))
    out.append(dict(name=r[0],skin=skin,hair=[int(x) for x in r[2].split(',')],eyes=[int(x) for x in r[3].split(',')],hairStyle=r[4],beard=r[5],glasses=int(r[6]),female=int(r[7]),age=int(r[8]),hat=r[9],torso=r[10],robe=int(r[11]),extra=int(r[12]),build=int(r[13] or 0)))
print(len(out)); json.dump(out,open('/home/claude/mh/chars.json','w'),ensure_ascii=False)
print(out[0]); print(out[3])
