/*Kareen Elias Kamel
1230509
Section 1*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//linked list
typedef struct Task *ptr;
struct Task
{
    int id;
    char tasks[100];
    char dates[50];
    double time;
    ptr next;
};
typedef ptr Linked_List;
typedef ptr Pos;
//stack
typedef struct PerformedTask*PtrStack;
typedef PtrStack Stack;
struct PerformedTask
{
    int id;
    char tasks[100];
    char dates[50];
    double time;
    PtrStack Next;
};
Pos FindPrevious(int id,Linked_List T)
{
    Pos P=T;
    while(P->next != NULL && P->next->id!= id)
    {
        P = P->next;
    }
    return P;

}
//return 1 if it is empty
int is_Empty(Linked_List T)
{
    return T->next==NULL;
}
//make empty list
Linked_List make_Empty()
{
    Linked_List T=(Linked_List)malloc(sizeof(struct Task));
    if(T==NULL)
    {
        printf("out of memory");
    }
    T->next=NULL;
    return T;
}
//insertion of nodes at end of the linked list
void insert (Linked_List T,int id,char name[100], char date[100],int timeT)
{
    if(T!=NULL)
    {
        ptr temp;
        temp=(ptr)malloc(sizeof(struct Task));
        ptr p=T;
        while(p->next!=NULL)
        {
            p=p->next;
        }
        temp->id=id;
        strcpy(temp->tasks,name);
        strcpy(temp->dates,date);
        temp->time=timeT;
        temp->next=NULL;
        p->next=temp;

        printf("A new task is inserted to you're ToDO List\n");
    }

    else
    {
        printf("no such a linked list");
    }

}
void printList(Linked_List T)
{
    if (T != NULL && !is_Empty(T))
    {
        Pos p = T->next;
        while (p != NULL)
        {
            printf("ID: %d,Task:%s,Date:%s,Time:%.2f hours\n",p->id, p->tasks, p->dates, p->time);
            p = p->next;
        }
    }
}

void readFile(Linked_List T)
{
    FILE*input = fopen("tasks.txt", "r");
    if (input == NULL)
    {
        printf("There is error in loading UNPERFORMED TASKS\n");
        return;
    }
    Pos t =T;
    ptr temp;
    char lines[200];
    while (fgets(lines, sizeof(lines), input))
    {
        temp = (ptr)malloc(sizeof(struct Task));
        char* token = strtok(lines, "#");
        if (token)
        {
            temp->id = atoi(token);
        }
        token = strtok(NULL, "#");
        if(token)
        {
            strcpy(temp->tasks,token);
        }
        token = strtok(NULL, "#");
        if(token)
        {
            strcpy(temp->dates,token);
        }
        token = strtok(NULL, "#");
        if(token)
        {
            temp->time= atof(token);
        }
        t->next=temp;
        temp->next = NULL;
        t=temp;

    }
    fclose(input);
    printf("unPerformedTasks are loaded\n");


}
void Delete(Linked_List T,int id)
{
    if(T!=NULL&&!is_Empty(T))
    {
        Pos p=T->next;
        while(p!=NULL)
        {
            if(p->id==id)
            {
                Pos prev=FindPrevious(id,T);
                if(prev->next!=NULL)
                {
                    prev->next=prev->next->next;
                    free(p);
                    printf("The task with id %d is removed from linked list\n",id);
                    return;
                }
            }

            p=p->next;
        }
        printf("the task with id %d is not in the list\n",id);

    }

    else
        printf("the to DoList is not found");
}

Pos searchTaskbyID(Linked_List T,int id)
{
    Pos found;

    if(T!=NULL&&!is_Empty(T))
    {
        found =T->next;
        while (found !=NULL)
        {
            if(found->id==id)
            {
                break;
            }
            found=found->next;
        }
    }

    else
    {
        printf("you're TODO list is Empty");

    }
    return found;

}
Pos searchTaskbyNAME(Linked_List T, char name[])
{
    Pos found;

    if(T!=NULL&&!is_Empty(T))
    {
        found =T->next;
        while (found !=NULL)
        {
            if(strcmp(found->tasks,name)==0)
            {
                break;
            }

            found=found->next;

        }

    }
    else
    {
        printf("you're TODO list is Empty");
    }
    return found;
}
//creation of stacks
Stack CreateStack()
{
    Stack s;
    s=(PtrStack)malloc (sizeof(struct PerformedTask));
    if(s==NULL)
        printf("out of space\n");
    s->Next=NULL;
    return s;
}
//insert to the stack
void Push(int id,char taskName[100],char date [100],int time,Stack s)
{
    PtrStack temp;
    temp=(PtrStack)malloc(sizeof(struct PerformedTask));
    if(temp==NULL)
        printf("out of space\n");
    else
    {
        temp->id=id;
        strcpy(temp->tasks,taskName);
        strcpy(temp->dates,date);
        temp->time=time;
        temp->Next=(s)->Next;
        (s)->Next=temp;

    }
}
int IsEmpty( Stack S )
{
    return S->Next == NULL;
}
//delete from stack
void Pop(Stack s)
{
    PtrStack top;
    if(IsEmpty(s))
        printf("Empty stack");
    else
    {
        top=s->Next;
        s->Next=s->Next->Next;
        free(top);
    }

}
void performTask(Linked_List unPerformedTask,Stack performedTasks )
{
    int choice;
    printf("Please choose 1)Task ID or 2) Task Name To Perform Task\n");
    scanf("%d",&choice);
    if(choice==1)
    {
        printf("Enter ID\n");
        int id;
        scanf("%d",&id);
        Pos found= searchTaskbyID(unPerformedTask,id);
        if (found ==NULL)
        {
            printf("the task with id %d is not in the list\n",id);
            return;
        }

        Push(found->id,found->tasks,found->dates,found->time,performedTasks);
        Delete(unPerformedTask,found->id);
        printf("The Task with id %d Is Performed\n",id);

    }
    else if (choice==2)
    {
        printf("please enter Task name\n");
        char taskName[100];
        gets(taskName);
        gets(taskName);
        Pos foundName=searchTaskbyNAME(unPerformedTask,taskName);
        if (foundName==NULL)
        {
            printf("the task Name %s is not in the list\n",taskName);
            return;
        }

        Push(foundName->id,foundName->tasks,foundName->dates,foundName->time,performedTasks);
        Delete(unPerformedTask,foundName->id);
        printf("The Task with Name %s Is Performed\n",taskName);


    }

    else
    {
        printf("you can not perform a task with choice\n");
    }
}
void printStack(Stack s)
{
    if (s== NULL || IsEmpty(s))
    {
        printf("You did not perform any task\n");
        return;
    }

    Stack temp = CreateStack();
    Stack temp1 = CreateStack();
    PtrStack top;

    while (!IsEmpty(s))
    {
        top = (s)->Next;
        Push(top->id, top->tasks, top->dates, top->time, temp);
        Push(top->id, top->tasks, top->dates, top->time, temp1);
        Pop(s);
    }

    printf("Performed Tasks:\n");
    while (!IsEmpty(temp1))
    {
        top = temp1->Next;
        printf("ID: %d , TASK NAME: %s, DUE TIME: %s, TIME: %f\n", top->id, top->tasks, top->dates, top->time);
        Pop(temp1);
    }

    while (!IsEmpty(temp))
    {
        top = temp->Next;
        Push(top->id, top->tasks, top->dates, top->time, s);
        Pop(temp);
    }
}

void unDo(Stack s,Linked_List UnperTasks,Linked_List unDo)
{
    if (s == NULL || IsEmpty(s))
    {
        printf("No performed tasks to undo.\n");
        return;
    }

    PtrStack Top=s->Next;
    insert(UnperTasks,Top->id,Top->tasks,Top->dates,Top->time);
    insert(unDo,Top->id,Top->tasks,Top->dates,Top->time);
    Pop(s);
    printf("The last task is undone\n");

}

void ViewPerformedTasks(Stack  performedTasks)
{
    printStack(performedTasks);

}
void writeToFile(Linked_List t,Linked_List D,Stack s)
{
    FILE*output= fopen("Report.txt", "w");
    if (output == NULL)
    {
        printf("Failed to open file\n");
        return;
    }
    Pos p=t->next;
    if(t!=NULL&&!is_Empty(t))
    {
        fprintf(output,"unPerformed Tasks\n");
        while(p!=NULL)
        {
            fprintf(output,"ID:%d ,TASK NAME :%s,DUE TIME :%s,TIME :%.2f\n",p->id,p->tasks,p->dates,p->time);
            p=p->next;
        }
        printf("unPerformed Tasks are loaded to the file \n");
    }
    else
    {
        fprintf(output,"There is No unperformed Task\n");
    }
    Pos d=D->next;
    if(d!=NULL&&!is_Empty(d))
    {
        fprintf(output,"unDo Tasks\n");
        while(d!=NULL)
        {
            fprintf(output,"ID:%d ,TASK NAME :%s,DUE TIME :%s,TIME :%.2f\n",d->id,d->tasks,d->dates,d->time);
            d=d->next;
        }
        printf("UnDO Tasks are loaded to the file \n");
    }
    else
    {
        fprintf(output,"There is NO undone Task\n");
    }


    if(!IsEmpty(s))
    {
        fprintf(output,"Performed Tasks\n");
        while (!IsEmpty(s))
        {
            PtrStack Top=s->Next;
            fprintf(output,"ID:%d ,TASK NAME :%s,DUE TIME :%s,TIME :%.2f\n",Top->id,Top->tasks,Top->dates,Top->time);
            Pop(s);
        }
        printf("Performed Tasks are loaded to the file \n");

    }
    else
    {
        fprintf(output,"There is No performed tasks\n");
    }
    fclose(output);
}


int main()
{
    Linked_List unPerformedTask=make_Empty();
    Linked_List unDoo=make_Empty();
    Stack performedTasks=CreateStack();
    int option;
    while (option!=10)
    {
        printf("Please choose from the Menue\n");
        printf("1-Load Tasks File\n2-Add a New Task\n3-Delete a Task\n4-Search for a Task\n5-View Unperformed Tasks\n");
        printf("6-Perform a Task\n7-Undo Last Performed Task\n8-View Performed Tasks\n9-Generate Summary Report\n10-Exit\n");
        scanf("%d",&option);
        switch(option)
        {
        case 1:
            readFile(unPerformedTask);
            break;
        case 2:

            printf("Enter the data for the Task\n");
            int id;
            printf("Enter the ID\n");
            scanf("%d",&id);
            ptr p=unPerformedTask;
            int k=1;
            while (p->next!=NULL)
            {
                if(p->id==id)
                {
                    k=0;
                    break;

                }
                p=p->next;
            }
            if(k==0)
            {
                printf("There is already a task with this ID %d\n",id);
                break;
            }

            char name[100];
            printf("Enter the Task Name\n");
            gets(name);
            gets(name);
            char Date[100];
            printf("Enter the the date\n");
            gets(Date);
            printf("Enter how much time you need\n");
            double  timeT;
            scanf("%lf",&timeT);
            insert (unPerformedTask,id,name,Date,timeT);
            break;

        case 3:
            printf("Enter the ID for the task you want to remove");
            int ID;
            scanf("%d",&ID);
            Delete(unPerformedTask,ID);

            break;
        case 4:
            printf("Please choose 1)Task ID or 2) Task Name For Searching for a task");
            int choice;
            scanf("%d",&choice);
            if (choice==1)
            {
                int id;
                printf("Please Enter the Task's ID");
                scanf("%d",&id);
                Pos found=searchTaskbyID(unPerformedTask,id);
                if(found!=NULL)
                    printf("ID:%d ,TASK NAME :%s,DUE TIME :%s,TIME :%.2f\n",found->id,found->tasks,found->dates,found->time);
                else
                    printf("The task with id %d  is not in the list\n",id);
            }
            else if (choice==2)
            {
                printf("Enter Task Name");
                char taskName[100];
                gets(taskName);
                gets(taskName);
                Pos foundName =searchTaskbyNAME(unPerformedTask,taskName);
                if(foundName!=NULL)
                    printf("ID:%d ,TASK NAME :%s,DUE TIME :%s,TIME :%.2f\n",foundName->id,foundName->tasks,foundName->dates,foundName->time);
                else
                    printf("The Task with Name %s is not in the list\n",taskName);

            }
            else
                printf("there is no other chioce");
            break;
        case 5:
            printf("view unperformed Tasks:\n");
            printList(unPerformedTask);
            break;
        case 6:
            performTask(unPerformedTask,performedTasks);

            break;
        case 7:
            unDo(performedTasks,unPerformedTask,unDoo);
            break;
        case 8:
            ViewPerformedTasks(performedTasks);
            break;
        case 9:
            writeToFile(unPerformedTask,unDoo,performedTasks);
            break;
        case 10 :
            printf("Exiting the System...\n");
            break;
        default :
            printf("choose other option!!\n");
        }

    }

    return 0;
}

