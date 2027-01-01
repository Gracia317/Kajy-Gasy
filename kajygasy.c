#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

typedef struct elt elt;
struct elt
{
  int chiffre;
  elt *suivant;
  elt *precedent;
};

typedef struct liste liste;
struct liste
{
  elt *tete;
  elt *queue;
  int taille;
};

void initialisation (liste *l);
void liberer(liste *l);
void insererEnFin(liste *l, int n);
int entrerNombre (liste *l );
liste inverse (liste *l);
void afficher(liste *l);
static const char *chiffre_unite(int d, int est_seul_ou_fin);
void parsing(liste *l);
int listeVersNombre(const liste *l, int *res);

static const char *unite[] = {"","iray","roa","telo","efatra","dimy","enina","fito","valo","sivy"};
static const char *dizaine[] = {"","folo","roapolo","telopolo","efapolo","dimampolo","enimpolo","fitopolo","valopolo","sivifolo"};
static const char *centaine[] = {"","zato","roanjato","telonjato","efajato","dimanjato","eninjato","fitonjato","valonjato","sivinjato"};
static const char *niveau[] = {"","arivo","alina","hetsy","tapitrisa"};

void initialisation (liste *l)
{
  l->tete=NULL;
  l->queue=NULL;
  l->taille=0;
}

void liberer(liste *l) 
{
  elt *e = l->tete;
  while (e) { elt *s = e->suivant; free(e); e = s; }
  initialisation(l);
}

void insererEnFin(liste *l, int n)
{
  elt *e=malloc(sizeof(*e));
  e->chiffre=n;
  e->suivant=NULL;
  e->precedent=l->queue;
  if (l->queue != NULL)
  {
    l->queue->suivant=e;
  }
  else
  {
    l->tete=e;
  }
  l->queue=e;
  l->taille++;
}

int entrerNombre (liste *l )
{
  /*while tsy mikitika espace (na entrée ilay utilisateur)
  dia miandry ny prochaine saisie
  ka izay chiffre ampidiriny eo dia lasa ao amin'ilay liste*/
  char nb[20];
  printf("Mampidira : ");
  if (!fgets(nb, sizeof(nb), stdin)) return 0;
  nb[strcspn(nb, "\n")] = '\0';
  
  int lg=strlen(nb);
  if (lg==0)
  {
    printf("Erreur de saisie\n");
    return 0;
  }
  
  int i;
  for (i=0; i<lg; i++) 
  {
    if (!isdigit((char)nb[i]))
    {
      printf("Erreur. %c n'est pas un chiffre\n", nb[i]);
      return -1;
    }
  }
  for (i=0; i<lg; i++) 
  {
    insererEnFin(l, nb[i] -'0');
  }
  return 1;
}

liste inverse (liste *l)
{
  elt *precedent=NULL;
  elt *courant=l->tete;
  elt *suivant;
  
  while (courant!=NULL)
  {
    suivant=courant->suivant;
    courant->suivant=precedent;
    precedent=courant;
    courant=suivant;
  }
  l->tete=precedent;
  return *l;
  /*Si l'utilisateur saisit 5001 il y aura un choix entre 1500 et 1005 ou bien 30001=>13000 ou 10003
  Raha hatra ka 10 100 600 n& 200 kosa dia mivoaka ho ohtr'izay ihnay*/
}

void afficher(liste *l)
{
  elt *c=l->tete;
  while(c!=NULL)
  {
      printf("%d",c->chiffre);
      c=c->suivant;
  }
  printf("\n");
}

static const char *chiffre_unite(int d, int est_seul_ou_fin)
{
  if (d == 1 && est_seul_ou_fin) return "iraika";
  return unite[d];
}

void parsing(liste *l)
{
  char lettre[500] = "";
  elt *c = l->tete; // Après inverse() : p=0 -> unités, p=1 -> dizaines, p=2 -> centaines
  int p = 0;
  
  while (c != NULL)
  {
    int d=c->chiffre;

    if (d!=0)
    {
      if (p==0) //UNITE
      {
        snprintf(lettre, sizeof(lettre), "%s", chiffre_unite(d, 1));
      }
      //====================================
      else if (p==1) //DIZAINE
      {
        int u_val;
        if (c->precedent != NULL) 
        {
          u_val=c->precedent->chiffre;
        }
        else
        {
          u_val=0;
        }
        
        if (u_val == 0)
        {
          if (lettre[0] != '\0')
          {
            strncat(lettre, " ", sizeof(lettre) - strlen(lettre) - 1);
          }
          strncat(lettre, dizaine[d], sizeof(lettre) - strlen(lettre) - 1);
        }
        else
        {
          if (d==1)
          {
            snprintf(lettre, sizeof(lettre), "%s ambin'ny %s", chiffre_unite(u_val, 1), dizaine[d]);
          }
          else
          {
            snprintf(lettre, sizeof(lettre), "%s amby %s", chiffre_unite(u_val, 1), dizaine[d]);
          }
        }
      }
      //==================================
      else if (p==2) //CENTAINE
      {
        if (lettre[0] != '\0' && d!=1)
        {
          strncat(lettre, " sy ", sizeof(lettre) - strlen(lettre) - 1);
        }
        else if (lettre[0] != '\0' && d==1)
        {
          strncat(lettre, " amby ", sizeof(lettre) - strlen(lettre) - 1);
        }
        strncat(lettre, centaine[d], sizeof(lettre) - strlen(lettre) - 1);
      }
      //=================================
      else if (p==3) //MILLIEME
      {
        char niv[20]="";
        const char *nom_niv=niveau[p-2];
        if (d > 1)
        {
          snprintf(niv, sizeof(niv), "%s %s", unite[d], nom_niv);
        }
        else if (d == 1)
        {
          snprintf(niv, sizeof(niv), "%s", nom_niv);
        }

        if (niv[0] != '\0')
        {
          if (lettre[0] != '\0')
          {
            strncat(lettre, " sy ", sizeof(lettre) - strlen(lettre) - 1);
          }
          strncat(lettre, niv, sizeof(lettre) - strlen(lettre) - 1);
        }
      }
      //===============================
      else if (p>=4 && p<=6) //alina na hetsy sy tapitrisa
      {
        char niv[20]="";
        const char *nom_niv=niveau[p-2];
        
        if (d==1)
        {
          snprintf(niv, sizeof(niv), "%s %s", "iray", nom_niv);
        }
        else if (d>1)
        {
          snprintf(niv, sizeof(niv), "%s %s", unite[d], nom_niv);
        }
        
        if (niv[0] != '\0')
        {
          if (lettre[0] != '\0')
          {
            strncat(lettre, " sy ", sizeof(lettre) - strlen(lettre) - 1);
          }
          strncat(lettre, niv, sizeof(lettre) - strlen(lettre) - 1);
        }
      }
      //==============================
      
    }
    p++;
    c = c->suivant;
  }

  printf("En lettres : %s\n", lettre);
}

int listeVersNombre(const liste *l, int *res)
{
  if (l->taille == 0 || l->taille > 18) return 0;

  int n = 0;
  const elt *c=l->queue;
  
  while (c!=NULL)
  {
    n = n * 10 + c->chiffre;
    c=c->precedent;
  }
  *res = n;
  return 1;
}
    
int main()
{
  liste l;
  int nombre;

  initialisation(&l);
  
  if (entrerNombre(&l) == 1 && listeVersNombre(&l, &nombre))
  {
    printf("Nombre : %d\n", nombre);
    printf("Double : %d\n", nombre * 2);
  }
  l=inverse(&l);
  printf("Le résulat : ");
  afficher(&l);
  l=inverse(&l);
  parsing(&l);
  return 0;
}
