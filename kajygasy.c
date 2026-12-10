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

void liberer(liste *l) {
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
  char nb[50];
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
  elt *c = l->tete; // Supposons ici la liste inversée : index 0 = unités, 1 = dizaines...
  int p = 0;

  while (c != NULL)
  {
    int d = c->chiffre;

    if (d != 0)
    {
      char tampon[128] = "";

      if (p==0)
      {
        snprintf(tampon, sizeof(tampon), "%s", chiffre_unite(d, 1));
      }
      else if (p==1)
      {
        int u_val=c->precedent ? c->precedent->chiffre : 0;
        if (u_val == 0)
        {
          snprintf(tampon, sizeof(tampon), "%s", dizaine[d]);
        }
        else
        {
          snprintf(tampon, sizeof(tampon), "%s ambin'ny %s", chiffre_unite(u_val, 1), dizaine[d]);
          lettre[0] = '\0';
        }
      }
      else if (p==2)
      {
        int u_val=c->precedent->precedent->chiffre;
        int d_val=c->precedent->chiffre;
        snprintf(tampon, sizeof(tampon), "%s ambin'ny %s amby %s", chiffre_unite(u_val, 1), dizaine[d_val], centaine[d]);
      }

      if (tampon[0] != '\0')
      {
        if (lettre[0] != '\0' && p != 1)
        {
          strcat(lettre, " ");
        }
        strcat(lettre, tampon);
      }
    }

    p++;
    c=c->suivant;
  }
  printf("En lettres : %s\n", lettre);
}
    
int main()
{
  liste l;
  initialisation(&l);
  entrerNombre(&l);
  parsing(&l);
  l=inverse(&l);
  printf("Le résulat : ");
  afficher(&l);
  return 0;
}
