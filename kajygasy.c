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
  /*Si l'utilisateur saisit 5001 il y aura un coix entre 1500 et 1005 ou bien 30001=>13000 ou 10003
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

void parsing(liste *l)
{
  char lettre[500]="";
  elt *c=l->tete;
  int t=l->taille;
  int p=0;
  while (c!=NULL)
  {
    if (p==0) continue;
    if (p==1) //dizaine
    {
      int f=c->precedent->chiffre;//unité
      int e=c->chiffre;//dizaine
      if (e==0) continue;
      char *v;
      if(e!=0 && f==0)
      {
        v=dizaine[e];
      }
      else
      {
        sprintf(lettre,"%s ambin'ny folo", unite[f]);
      }
    }
    p++;
    
    int d=c->chiffre;
    if (d==0) continue;
    char *u;
    if (d==1)
    {
      u="iraika";
      strcpy(lettre,u);
    }
    else
    {
      u=unite[d];
      strcpy(lettre,u);
    }
    c=c->suivant;
  }
  printf("En lettres: %s\n", lettre);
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
