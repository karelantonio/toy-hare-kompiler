from dataclasses import dataclass, asdict
from typing import Optional
from json import dumps



@dataclass
class SetTokenAndGotoReturn:
    ret: str

    def to_c(self, out:list[str], ind="        "):
        out.append(ind + "tk->tag = "+self.ret+";")
        out.append(ind + "goto done;")


class GoTo0:
    def to_c(self, out:list[str], ind="        "):
        out.append(ind+"goto st_0;")


@dataclass
class TrieNode:
    pos: int
    value: object
    hint: str|None
    edges: dict[str,int]
    fallback: str|None

    def add(self, path:str, val=GoTo0(), fallback:str="goto invalid;", bld=""):
        global nodes
        
        if len(path)==0:
            self.value = val
            return

        c = path[0]
        if c not in self.edges:
            newid = len(nodes)
            self.edges[c]=newid
            nodes.append(TrieNode(pos=newid, value=None, hint=bld+c, edges=dict(), fallback=fallback))
            nodes[self.edges[c]].fallback = fallback
        nodes[self.edges[c]].add(path[1:], val, fallback=fallback, bld=bld+c)

    def to_c(self, out:list[str]):
        out.append(f"st_{self.pos}:" + ("" if not self.hint else f" /* {self.hint} */"))
        
        if len(self.edges)>0:
            out.append("    c = buffer_peek(b);")
            out.append("    switch(c){")

            for char, to in self.edges.items():
                out.append(f"    case '{char}': buffer_consume(b); goto st_{to};")
            out.append("    default:")
            if self.value is None:
                out.append(f"        {self.fallback}")
            else:
                self.value.to_c(out)
            out.append("    }")
        else:
            if self.value is None:
                out.append(f"    {self.fallback}")
            else:
                self.value.to_c(out, ind="    ");
        out.append("");


nodes = [TrieNode(pos=0, value=None, hint="(empty string)", edges=dict(), fallback=None)]

KWS = """
@fini @init @offset @packed @symbol @test @threadlocal
"""

for kw in KWS.split():
    nodes[0].add(kw, fallback="goto invalid_attr;", val=SetTokenAndGotoReturn(ret="TK_ATTR_" + kw.upper().replace("@", "")))

# Build C fsm
data = []
data.append("#include <stdbool.h>")
data.append("#include <buffer.h>")
data.append("#include <lex.h>")
data.append("")
data.append("bool lex_attrs(struct buffer* b, struct lex_tk* tk) {")
data.append("    int16_t c;")
data.append("")

for s in nodes:
    s.to_c(data)

# The final state
data.append("invalid:")
data.append("    tk->tag = TK_ATTR_INVALID;")
data.append("    ")
data.append("    while(1){")
data.append("        c = buffer_peek(b);")
data.append("        if('a'<=c && c<='z' || 'A'<=c && c<='Z' || c=='_' || '0'<=c&&c<='9'){")
data.append("            buffer_consume(b);")
data.append("        }else{")
data.append("            goto done;")
data.append("        }")
data.append("    }")
data.append("    goto done;")
data.append("literally_invalid:")
data.append("    tk->tag = TK_ERROR;")
data.append("    return false;")
data.append("done:")
data.append("")
data.append("    return true;")

data.append("}")

print("\n".join(data))
