:- dynamic yes/1, no/1.

ask(Q) :-
    yes(Q), !.
ask(Q) :-
    no(Q), !, fail.
ask(Q) :-
    write('Do you have '), write(Q), write('? (yes/no): '),
    read(Ans), nl,
    (Ans == yes -> assertz(yes(Q)); assertz(no(Q)), fail).

class(mammal) :-
    ask(gives_milk).

class(bird) :-
    ask(lays_eggs),
    ask(can_fly).

class(fish) :-
    ask(lays_eggs),
    ask(lives_in_water).

class(reptile) :-
    ask(lays_eggs).

identify :-
    class(C), !,
    write('Animal class: '), write(C), nl,
    undo.
identify :-
    write('Animal class: unknown'), nl,
    undo.

undo :- retract(yes(_)), fail.
undo :- retract(no(_)), fail.
undo.
