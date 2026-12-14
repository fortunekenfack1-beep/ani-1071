#include <iostream>
#include <string>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m;
    if (!(cin >> m))
    {
        return 0;
    }

    long long taille = 0;
    bool has_exe = false;
    bool has_dll = false;
    bool has_donnee = false;
    bool has_mode = false;
    bool exe_debug = false;

    for (int i = 0; i < m; i++)
    {
        string nom;
        string categorie;
        long long taille_fichier;
        int release;
        cin >> nom >> categorie >> taille_fichier >> release;
        taille += taille_fichier;
        if (categorie == "EXE")
        {
            has_exe = true;
            if (release == 0)
            {
                exe_debug = true;
            }
        }
        else
        {
            if (categorie == "DLL")
            {
                has_dll = true;
            }
            else
            {
                if (categorie == "DONNEE")
                {
                    has_donnee = true;
                }
                else
                {
                    if (categorie == "MODE_EMPLOI")
                    {
                        has_mode = true;
                    }
                }
            }
        }
    }

    int manquantes = 0;
    if (!has_exe)
    {
        cout << "MANQUE EXE" << "\n";
        manquantes++;
    }
    if (!has_dll)
    {
        cout << "MANQUE DLL" << "\n";
        manquantes++;
    }
    if (!has_donnee)
    {
        cout << "MANQUE " << "\n";
        manquantes++;
    }
    if (!has_mode)
    {
        cout << "MANQUE MODE_EMPLOI" << "\n";
        manquantes++;
    }

    cout << "TAILLE " << taille << "\n";
    cout << "MANQUANTES " << manquantes << "\n”";
    if (manquantes > 0)
    {
        cout << "VERDICT INCOMPLET" <<"\n";
    }
    else
    {
        if (exe_debug)
        {
            cout << "VERDICT DEBUG" <<"\n";
        }
        else
        {
            cout << "VERDICT COMPLET" << "\n";
        }
    }
    return 0;
}
