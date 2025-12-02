import matplotlib.pyplot as plt
import networkx as nx
import sys
import os
import textwrap

def get_leaf_count(G, node, memo=None):
    '''Conta recursivamente quantas folhas (palavras) existem sob um nó'''
    if memo is None: memo = {}
    if node in memo: return memo[node]
    
    children = list(G.neighbors(node))
    if not children:
        memo[node] = 1
        return 1
    
    count = sum(get_leaf_count(G, c, memo) for c in children)
    memo[node] = count
    return count

def hierarchy_pos(G, root=None, width=1., vert_gap=0.2, vert_loc=0, xcenter=0.5):
    '''
    Posiciona os nós de forma que sub-árvores maiores tenham mais espaço horizontal.
    '''
    if not nx.is_tree(G):
        return nx.spring_layout(G)

    # Pré-calcula contagem de folhas para distribuir largura proporcionalmente
    leaf_counts = {}
    get_leaf_count(G, root, leaf_counts)
    
    pos = _hierarchy_pos(G, root, width, vert_gap, vert_loc, xcenter, leaf_counts=leaf_counts)
    return pos

def _hierarchy_pos(G, root, width=1., vert_gap=0.2, vert_loc=0, xcenter=0.5, pos=None, parent=None, leaf_counts=None):
    if pos is None:
        pos = {root: (xcenter, vert_loc)}
    else:
        pos[root] = (xcenter, vert_loc)
    
    children = list(G.neighbors(root))
    if not isinstance(G, nx.DiGraph) and parent is not None:
        children.remove(parent)
        
    if len(children) != 0:
        # A largura total disponível (width) é dividida proporcionalmente ao número de folhas de cada filho
        total_leaves = sum(leaf_counts[child] for child in children)
        
        current_x = xcenter - width / 2
        
        for child in children:
            child_leaves = leaf_counts[child]
            # Regra de 3 simples: Se o filho tem 30% das folhas, ganha 30% do espaço
            child_width = width * (child_leaves / total_leaves)
            
            child_center = current_x + child_width / 2
            
            _hierarchy_pos(G, child, child_width, vert_gap, vert_loc-vert_gap, child_center, pos, parent=root, leaf_counts=leaf_counts)
            
            current_x += child_width
            
    return pos

def plot_tree(filename, output_name, title_phrase):
    G = nx.DiGraph()
    labels = {}
    edge_labels = {}
    
    try:
        with open(filename, 'r') as f:
            for line in f:
                parts = line.strip().split(';')
                if len(parts) < 4: continue
                
                node_id = parts[0]
                label = parts[1].replace("\\n", "\n")
                left_id = parts[2]
                right_id = parts[3]
                
                G.add_node(node_id)
                labels[node_id] = label
                
                if left_id != "0":
                    G.add_edge(node_id, left_id)
                    edge_labels[(node_id, left_id)] = "0"
                
                if right_id != "0":
                    G.add_edge(node_id, right_id)
                    edge_labels[(node_id, right_id)] = "1"
                    
    except FileNotFoundError:
        print(f"Arquivo {filename} não encontrado.")
        return

    if len(G) == 0:
        print(f"Grafo vazio em {filename}.")
        return

    # Encontrar raiz
    root = [n for n, d in G.in_degree() if d == 0]
    if root:
        # width=20 dá mais espaço matemático para as coordenadas X
        pos = hierarchy_pos(G, root=root[0], width=20.0)
    else:
        pos = nx.spring_layout(G)

    # Aumentei o tamanho da figura para (20, 10) - Mais largo
    plt.figure(figsize=(20, 10))
    
    nx.draw_networkx_nodes(G, pos, node_size=2000, node_color="#d1f2eb", edgecolors="#145a32")
    # font_size reduzido levemente para 8 para caber melhor
    nx.draw_networkx_labels(G, pos, labels=labels, font_size=8, font_color="black")
    nx.draw_networkx_edges(G, pos, edge_color="gray", arrows=True)
    nx.draw_networkx_edge_labels(G, pos, edge_labels=edge_labels, font_color="red", font_size=8)
    
    wrapped_title = textwrap.fill(title_phrase, width=80)
    plt.title(f"Arvore de Huffman:\n\"{wrapped_title}\"", fontsize=14, fontweight='bold')
    plt.axis('off')
    
    plt.savefig(output_name, format="PNG", dpi=100, bbox_inches='tight') # bbox_inches remove bordas brancas excessivas
    plt.close()
    print(f"Gerado: {output_name}")

if __name__ == "__main__":
    if len(sys.argv) < 4:
        print("Uso: python3 plot_tree.py <input.txt> <output.png> \"<frase do título>\"")
    else:
        plot_tree(sys.argv[1], sys.argv[2], sys.argv[3])