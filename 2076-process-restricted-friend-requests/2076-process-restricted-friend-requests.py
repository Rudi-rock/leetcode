class Solution:
    def friendRequests(self, n, restrictions, requests):
        parent = list(range(n))
        rank = [0] * n
        
        def find(x):
            if parent[x] != x:
                parent[x] = find(parent[x])
            return parent[x]
        
        def union(x, y):
            px, py = find(x), find(y)
            if px == py:
                return
            if rank[px] < rank[py]:
                px, py = py, px
            parent[py] = px
            if rank[px] == rank[py]:
                rank[px] += 1
        
        result = []
        
        for u, v in requests:
            pu, pv = find(u), find(v)
            
            # Check if merging would violate any restriction
            blocked = False
            for x, y in restrictions:
                px, py = find(x), find(y)
                # If one restricted person is in u's group and other in v's group
                if (px == pu and py == pv) or (px == pv and py == pu):
                    blocked = True
                    break
            
            if blocked:
                result.append(False)
            else:
                union(u, v)
                result.append(True)
        
        return result