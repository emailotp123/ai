:- dynamic yes/1, no/1.

ask(Q) :-
    yes(Q), !.
ask(Q) :-
    no(Q), !, fail.
ask(Q) :-
    write('Do you have '), write(Q), write('? (yes/no): '),
    read(Ans), nl,
    (Ans == yes -> assertz(yes(Q)); assertz(no(Q)), fail).

class(fruit) :-
    ask(is_sweet),
    ask(grows_on_tree).

class(vegetable) :-
    ask(is_root).

identify :-
    class(C), !,
    write('Class: '), write(C), nl,
    undo.
identify :-
    write('Class: unknown'), nl,
    undo.

undo :- retract(yes(_)), fail.
undo :- retract(no(_)), fail.
undo.
