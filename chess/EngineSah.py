class Mutare:
    def __init__(self, start_sq, end_sq, tabla):
        self.rand_start = start_sq[0]
        self.col_start = start_sq[1]
        self.rand_final = end_sq[0]
        self.col_final = end_sq[1]
        self.piesa_mutata = tabla[self.rand_start][self.col_start]
        self.piesa_capturata = tabla[self.rand_final][self.col_final]
        
    def __eq__(self, other):
        if isinstance(other, Mutare):
            return self.rand_start == other.rand_start and self.col_start == other.col_start and  \
                    self.rand_final == other.rand_final and self.col_final == other.col_final
        return False

class StareJoc:
    def __init__(self):
        self.tabla = [
            ["br", "bn", "bb", "bq", "bk", "bb", "bn", "br"],
            ["bp", "bp", "bp", "bp", "bp", "bp", "bp", "bp"],
            ["--", "--", "--", "--", "--", "--", "--", "--"],
            ["--", "--", "--", "--", "--", "--", "--", "--"],
            ["--", "--", "--", "--", "--", "--", "--", "--"],
            ["--", "--", "--", "--", "--", "--", "--", "--"],
            ["wp", "wp", "wp", "wp", "wp", "wp", "wp", "wp"],
            ["wr", "wn", "wb", "wq", "wk", "wb", "wn", "wr"]
        ]
        self.rand_alb = True # cine incepe primul
        self.jurnal_mutari = [] # folosim pentru undo
        self.locatie_rege_alb = (7, 4)
        self.locatie_rege_negru = (0, 4)
        
        # --- Variabile pentru finalul jocului ---
        self.sah_mat = False
        self.remiza = False
        self.remiza_material = False

    # --- Logica pentru fiecare piesa ---
    
    def get_mutari_pion(self, r, c, mutari):
        if self.rand_alb: # Pioni albi
            if self.tabla[r-1][c] == "--":
                mutari.append(Mutare((r, c), (r-1, c), self.tabla))
                if r == 6 and self.tabla[r-2][c] == "--":
                    mutari.append(Mutare((r, c), (r-2, c), self.tabla))
            if c-1 >= 0: # Captura stanga
                if self.tabla[r-1][c-1][0] == 'b': mutari.append(Mutare((r, c), (r-1, c-1), self.tabla))
            if c+1 <= 7: # Captura dreapta
                if self.tabla[r-1][c+1][0] == 'b': mutari.append(Mutare((r, c), (r-1, c+1), self.tabla))     
        else: # Pioni negri
            if self.tabla[r+1][c] == "--":
                mutari.append(Mutare((r, c), (r+1, c), self.tabla))
                if r == 1 and self.tabla[r+2][c] == "--":
                    mutari.append(Mutare((r, c), (r+2, c), self.tabla))
            if c-1 >= 0:
                if self.tabla[r+1][c-1][0] == 'w': mutari.append(Mutare((r, c), (r+1, c-1), self.tabla))
            if c+1 <= 7:
                if self.tabla[r+1][c+1][0] == 'w': mutari.append(Mutare((r, c), (r+1, c+1), self.tabla))

    def get_mutari_turn(self, r, c, mutari):
        directii = [(-1, 0), (0, -1), (1, 0), (0, 1)]
        enemy_color = 'b' if self.rand_alb else 'w' # sliding piece
        for d in directii:
            for i in range(1, 8):
                end_row = r + d[0] * i
                end_col = c + d[1] * i
                if 0 <= end_row < 8 and 0 <= end_col < 8:
                    piesa_destinatie = self.tabla[end_row][end_col]
                    if piesa_destinatie == "--": mutari.append(Mutare((r, c), (end_row, end_col), self.tabla))
                    elif piesa_destinatie[0] == enemy_color: # piesa_destinatie[0] reprezinta culoarea 'b' sau 'w'
                        mutari.append(Mutare((r, c), (end_row, end_col), self.tabla))
                        break
                    else: break
                else: break

    def get_mutari_nebun(self, r, c, mutari):
        directii = [(-1, -1), (-1, 1), (1, -1), (1, 1)]
        enemy_color = 'b' if self.rand_alb else 'w' # sliding piece
        for d in directii:
            for i in range(1, 8):
                end_row = r + d[0] * i
                end_col = c + d[1] * i
                if 0 <= end_row < 8 and 0 <= end_col < 8:
                    piesa_destinatie = self.tabla[end_row][end_col]
                    if piesa_destinatie == "--": mutari.append(Mutare((r, c), (end_row, end_col), self.tabla))
                    elif piesa_destinatie[0] == enemy_color:
                        mutari.append(Mutare((r, c), (end_row, end_col), self.tabla))
                        break
                    else: break
                else: break

    def get_mutari_cal(self, r, c, mutari):
        sarituri = [(-2, -1), (-2, 1), (-1, -2), (-1, 2), (1, -2), (1, 2), (2, -1), (2, 1)]
        ally_color = 'w' if self.rand_alb else 'b' # leaping piece
        for s in sarituri:
            end_row = r + s[0]
            end_col = c + s[1]
            if 0 <= end_row < 8 and 0 <= end_col < 8:
                piesa_destinatie = self.tabla[end_row][end_col]
                if piesa_destinatie[0] != ally_color:
                    mutari.append(Mutare((r, c), (end_row, end_col), self.tabla))

    def get_mutari_regina(self, r, c, mutari):
        self.get_mutari_turn(r, c, mutari)
        self.get_mutari_nebun(r, c, mutari)

    def get_mutari_rege(self, r, c, mutari):
        miscari = [(-1, -1), (-1, 0), (-1, 1), (0, -1), (0, 1), (1, -1), (1, 0), (1, 1)]
        ally_color = 'w' if self.rand_alb else 'b' # leaping piece
        for i in range(8):
            end_row = r + miscari[i][0]
            end_col = c + miscari[i][1]
            if 0 <= end_row < 8 and 0 <= end_col < 8:
                piesa_destinatie = self.tabla[end_row][end_col]
                if piesa_destinatie[0] != ally_color:
                    mutari.append(Mutare((r, c), (end_row, end_col), self.tabla))

    # --- Functii de verificare ---

    def get_toate_mutarile_posibile(self):
        mutari = []
        for r in range(8):
            for c in range(8):
                randul_piesei = self.tabla[r][c][0] 
                if (randul_piesei == 'w' and self.rand_alb) or (randul_piesei == 'b' and not self.rand_alb):
                    piesa = self.tabla[r][c][1]
                    
                    if piesa == 'p': 
                        self.get_mutari_pion(r, c, mutari)
                    elif piesa == 'r': 
                        self.get_mutari_turn(r, c, mutari)
                    elif piesa == 'b':
                        self.get_mutari_nebun(r, c, mutari)
                    elif piesa == 'n': 
                        self.get_mutari_cal(r, c, mutari)
                    elif piesa == 'k': 
                        self.get_mutari_rege(r, c, mutari)
                    elif piesa == 'q': 
                        self.get_mutari_regina(r, c, mutari)
        return mutari

    # Verifica daca inamicul ataca patratul (r, c)
    def patrat_atacat(self, r, c):
        self.rand_alb = not self.rand_alb # inversam randul ca sa aflam mutarile culorii opuse
        mutari_inamic = self.get_toate_mutarile_posibile() # aici stim mutarile inamicului
        self.rand_alb = not self.rand_alb 
        
        for mutare in mutari_inamic:
            if mutare.rand_final == r and mutare.col_final == c:
                return True # aici aflam daca patratul este atacat
        return False

    # Verifica daca jucatorul curent este atacat
    def este_in_sah(self):
        if self.rand_alb:
            return self.patrat_atacat(self.locatie_rege_alb[0], self.locatie_rege_alb[1])
        else:
            return self.patrat_atacat(self.locatie_rege_negru[0], self.locatie_rege_negru[1])

    # Verifica material insuficient (daca mai sunt doar doi regi, s.n. material insuficient de sah mat => remiza) 
    def verifica_material_insuficient(self):
        numar_piese = 0
        for r in range(8):
            for c in range(8):
                if self.tabla[r][c] != "--":
                    numar_piese += 1
                    if numar_piese > 2:
                        return False
        return True # daca sunt doar doua piese, au ramas doar regii deci este remiza


    # --- Logica principala---


    # Functia de mutare 
    def face_mutare(self, mutare):
        self.tabla[mutare.rand_start][mutare.col_start] = "--"
        self.tabla[mutare.rand_final][mutare.col_final] = mutare.piesa_mutata
        self.jurnal_mutari.append(mutare) 
        self.rand_alb = not self.rand_alb 
        
        # Actualizam pozitia regelui daca l-am mutat
        if mutare.piesa_mutata == 'wk':
            self.locatie_rege_alb = (mutare.rand_final, mutare.col_final)
        elif mutare.piesa_mutata == 'bk':
            self.locatie_rege_negru = (mutare.rand_final, mutare.col_final)

        # Promovare Pion (devine automat regina)
        if mutare.piesa_mutata == 'wp' and mutare.rand_final == 0:
            self.tabla[mutare.rand_final][mutare.col_final] = 'wq'
        if mutare.piesa_mutata == 'bp' and mutare.rand_final == 7:
            self.tabla[mutare.rand_final][mutare.col_final] = 'bq'

    # Functia UNDO
    def anuleaza_mutare(self):
        if len(self.jurnal_mutari) != 0:
            mutare = self.jurnal_mutari.pop()
            self.tabla[mutare.rand_start][mutare.col_start] = mutare.piesa_mutata
            self.tabla[mutare.rand_final][mutare.col_final] = mutare.piesa_capturata
            self.rand_alb = not self.rand_alb
            
            # Actualizarea pozitiei regelui inapoi
            if mutare.piesa_mutata == 'wk':
                self.locatie_rege_alb = (mutare.rand_start, mutare.col_start)
            elif mutare.piesa_mutata == 'bk':
                self.locatie_rege_negru = (mutare.rand_start, mutare.col_start)

    # --- Verificarea mutarilor valide ---
    def get_mutari_valide(self):
        mutari_posibile = self.get_toate_mutarile_posibile()
        for i in range(len(mutari_posibile) - 1, -1, -1): # bucla for inversa ca sa nu afectam indicii elementelor pe care inca nu le am parcurs cand dam remove
            mutare_curenta = mutari_posibile[i]
            self.face_mutare(mutare_curenta)
            self.rand_alb = not self.rand_alb 
            if self.este_in_sah():
                mutari_posibile.remove(mutare_curenta)
            self.rand_alb = not self.rand_alb
            self.anuleaza_mutare()
            
        # Verificam Sah Mat sau remiza
        if len(mutari_posibile) == 0:
            if self.este_in_sah():
                self.sah_mat = True
            else:
                self.remiza = True
        else:
            self.sah_mat = False
            self.remiza = False
            
        # Verificarea remizei pt material insuficient pentru Sah Mat
        if self.verifica_material_insuficient():
            self.remiza_material = True
        else:
            self.remiza_material = False
            
        return mutari_posibile