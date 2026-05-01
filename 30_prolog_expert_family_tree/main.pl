:- dynamic yes/1, no/1.

parent(john, mary).
parent(john, paul).
parent(mary, anne).
parent(paul, tom).
parent(anne, lisa).
parent(tom, sam).

grandparent(X, Y) :-
    parent(X, Z),
    parent(Z, Y).

ancestor(X, Y) :-
    parent(X, Y).
ancestor(X, Y) :-
    parent(X, Z),
    ancestor(Z, Y).

ask_relation :-
    write('Enter first name (atom): '),
    read(A), nl,
    write('Enter second name (atom): '),
    read(B), nl,
    (parent(A, B) ->
        write('Relation: parent')
    ; grandparent(A, B) ->
        write('Relation: grandparent')
    ; ancestor(A, B) ->
        write('Relation: ancestor')
    ;
        write('Relation: no')
    ),
    nl.
