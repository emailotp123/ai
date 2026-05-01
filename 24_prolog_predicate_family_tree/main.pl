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

sibling(X, Y) :-
    parent(Z, X),
    parent(Z, Y),
    X \= Y.

ancestor(X, Y) :-
    parent(X, Y).
ancestor(X, Y) :-
    parent(X, Z),
    ancestor(Z, Y).

children_of(P) :-
    findall(C, parent(P, C), List),
    write(List), nl.

start :-
    write('Example queries:'), nl,
    write('parent(john, mary).'), nl,
    write('grandparent(john, anne).'), nl,
    write('sibling(mary, paul).'), nl,
    write('ancestor(john, sam).'), nl,
    write('children_of(john).'), nl.
