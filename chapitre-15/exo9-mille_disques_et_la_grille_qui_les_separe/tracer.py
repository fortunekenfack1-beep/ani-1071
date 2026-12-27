






import re
import matplotlib.pyplot as plt

tailles = []
tests_naifs = []
tests_grille = []

with open("mesures.txt", "r", encoding="utf-8") as fichier:
    for ligne in fichier:
        valeurs = re.search(
            r"disques : (\d+), naif tests : (\d+), "
            r"grille tests : (\d+)",
            ligne
        )

        if valeurs:
            tailles.append(int(valeurs.group(1)))
            tests_naifs.append(int(valeurs.group(2)))
            tests_grille.append(int(valeurs.group(3)))

plt.figure(figsize=(9, 6))

plt.plot(
    tailles, tests_naifs,
    marker="o", label="Methode naive"
)

plt.plot(
    tailles, tests_grille,
    marker="s", label="Methode avec grille"
)

plt.xlabel("Nombre de disques")
plt.ylabel("Nombre de tests de collision")
plt.title("Comparaison des couts : methode naive et grille")
plt.legend()
plt.grid(True)

plt.tight_layout()
plt.savefig("courbe.png", dpi=150)

plt.show()
