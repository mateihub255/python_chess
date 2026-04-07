import pygame
import os
import EngineSah

LATIME = 512
INALTIME = 552
DIMENSIUNE = 8
MARIME_PATRAT = 512 // 8
MAX_FPS = 15
imagini_piese = {}

def incarca_imaginile():
    piese = ['wp', 'wr', 'wn', 'wb', 'wk', 'wq', 'bp', 'br', 'bn', 'bb', 'bk', 'bq']
    folder_curent = os.path.dirname(__file__)
    cale_imagini = os.path.join(folder_curent, "images")
    for piesa in piese:
            cale_completa = os.path.join(cale_imagini, piesa + ".png")
            imagini_piese[piesa] = pygame.transform.scale(pygame.image.load(cale_completa), (MARIME_PATRAT, MARIME_PATRAT))

def main():
    pygame.init()
    ecran = pygame.display.set_mode((LATIME, INALTIME))
    pygame.display.set_caption("Sah cu Python")
    ceas = pygame.time.Clock()
    ecran.fill(pygame.Color("white"))
    
    stare_joc = EngineSah.StareJoc() 
    mutari_valide = stare_joc.get_mutari_valide() 
    mutare_facuta = False 

    incarca_imaginile()

    font_joc = pygame.font.SysFont('Arial', 32, True, False) # fontul este bold, nu italic, marime 32

    ruleaza = True
    patrat_selectat = ()
    clickuri_jucator = []

    while ruleaza:
        for e in pygame.event.get(): # coada de evenimente, tine jocul mergand, verificam tipul de eveniment
            if e.type == pygame.QUIT:
                ruleaza = False
            
            elif e.type == pygame.MOUSEBUTTONDOWN:
                # daca e sah mat, nu mai lasam jucatorul sa dea click
                if not stare_joc.sah_mat and not stare_joc.remiza:
                    location = pygame.mouse.get_pos()
                    col = location[0] // MARIME_PATRAT 
                    row = location[1] // MARIME_PATRAT
                    
                    if patrat_selectat == (row, col): 
                        patrat_selectat = ()
                        clickuri_jucator = []
                    else:
                        patrat_selectat = (row, col)
                        clickuri_jucator.append(patrat_selectat)
                    
                    if len(clickuri_jucator) == 2: 
                        mutare = EngineSah.Mutare(clickuri_jucator[0], clickuri_jucator[1], stare_joc.tabla)
                        
                        mutare_valida_gasita = False
                        for i in range(len(mutari_valide)):
                            if mutare == mutari_valide[i]:
                                stare_joc.face_mutare(mutari_valide[i])
                                mutare_facuta = True
                                mutare_valida_gasita = True
                                patrat_selectat = ()
                                clickuri_jucator = []
                        
                        if not mutare_valida_gasita:
                            clickuri_jucator = [patrat_selectat]
            
            elif e.type == pygame.KEYDOWN:
                if e.key == pygame.K_z: 
                    stare_joc.anuleaza_mutare()
                    mutare_facuta = True 

        if mutare_facuta:
            mutari_valide = stare_joc.get_mutari_valide()
            mutare_facuta = False

        deseneaza_starea_jocului(ecran, stare_joc, font_joc) 
        ceas.tick(MAX_FPS)
        pygame.display.flip()

# --- Mai jos avem functii de desenat Tabla, Lipit Piesele, Afisat Textul ---

def deseneaza_starea_jocului(ecran, stare_joc, font):
    deseneaza_tabla(ecran) # face tabla sa arate cum ar trebui ()
    deseneaza_piesele(ecran, stare_joc.tabla) # muta piesele, actualizeaza tabla
    deseneaza_text(ecran, stare_joc, font)

def deseneaza_tabla(ecran):
    colors = [pygame.Color(245, 242, 230), pygame.Color(0, 103, 79)] # Culori Patrate
    for r in range(DIMENSIUNE):
        for c in range(DIMENSIUNE):
            color = colors[((r + c) % 2)] # daca suma coord e nr impar, alb-crem, daca e par, verde. %2 ne da 0 sau 1, deci 0-alb, 1-verde, in cazul nostru
            pygame.draw.rect(ecran, color, pygame.Rect(c*MARIME_PATRAT, r*MARIME_PATRAT, MARIME_PATRAT, MARIME_PATRAT))

def deseneaza_piesele(ecran, tabla):
    for r in range(DIMENSIUNE):
        for c in range(DIMENSIUNE):
            piesa = tabla[r][c]
            if piesa != "--":
                ecran.blit(imagini_piese[piesa], pygame.Rect(c*MARIME_PATRAT, r*MARIME_PATRAT, MARIME_PATRAT, MARIME_PATRAT))

def deseneaza_text(ecran, stare_joc, font):
    # Status, text cine muta
    zona_status = pygame.Rect(0, 512, LATIME, 40) #
    pygame.draw.rect(ecran, pygame.Color("black"), zona_status)

    if stare_joc.sah_mat or stare_joc.remiza or stare_joc.remiza_material:
        
        # -- Overlay --
        overlay = pygame.Surface((LATIME, 512))
        overlay.set_alpha(100) # Opacitatea / Transparenta - Pt fereastra de final de joc
        overlay.fill(pygame.Color("black"))
        ecran.blit(overlay, (0, 0))

        # -- Mesaje --
        if stare_joc.sah_mat:
            castigator = "Negrul" if stare_joc.rand_alb else "Albul"
            mesaj = f"SAH MAT! {castigator} castiga!"
            culoare = pygame.Color('red')
        elif stare_joc.remiza:
            mesaj = "REMIZA!"
            culoare = pygame.Color('yellow')
        elif stare_joc.remiza_material:
            mesaj = "REMIZA!"
            culoare = pygame.Color('yellow')

        text_final = font.render(mesaj, True, culoare)
        text_umbra = font.render(mesaj, True, pygame.Color("black")) # pt umbra la text final
        rect_final = text_final.get_rect(center=(LATIME/2, 512/2))
        
        ecran.blit(text_umbra, (rect_final.x + 2, rect_final.y + 2)) #  mutam textul doar ca pe negru cativa pixeli mai jos si stanga (umbra)
        ecran.blit(text_final, rect_final)
        
        text_restart = font.render("Apasa 'Z' pentru Undo sau inchide jocul.", True, pygame.Color("white"))
        text_restart = pygame.transform.scale(text_restart, (int(text_restart.get_width()*0.6), int(text_restart.get_height()*0.6)))
        rect_restart = text_restart.get_rect(center=(LATIME/2, 532))
        ecran.blit(text_restart, rect_restart)

    else:
        cine_muta = "ALB" if stare_joc.rand_alb else "NEGRU"
        culoare_text = pygame.Color("white")
        mesaj = f"Urmatorul: {cine_muta}"
        if stare_joc.este_in_sah():
            mesaj += " (SAH!)"
            culoare_text = pygame.Color("red")
        text_rand = font.render(mesaj, True, culoare_text)
        text_rect = text_rand.get_rect(center=(LATIME/2, 532))
        ecran.blit(text_rand, text_rect)

if __name__ == "__main__": # jocul porneste doar cand pornim main.py 
    main()