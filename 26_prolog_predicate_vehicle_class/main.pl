:- dynamic yes/1, no/1.

ask(Q) :-
    yes(Q), !.
ask(Q) :-
    no(Q), !, fail.
ask(Q) :-
    write('Do you have '), write(Q), write('? (yes/no): '),
    read(Ans), nl,
    (Ans == yes -> assertz(yes(Q)); assertz(no(Q)), fail).

class(airplane) :-
    ask(can_fly).

class(boat) :-
    ask(can_float).

class(car) :-
    ask(has_motor),
    ask(wheels_4).

class(motorbike) :-
    ask(has_motor),
    ask(wheels_2).

class(bicycle) :-
    ask(wheels_2),
    ask(no_motor).

class(truck) :-
    ask(has_motor),
    ask(wheels_6plus).

identify :-
    class(C), !,
    write('Vehicle class: '), write(C), nl,
    undo.
identify :-
    write('Vehicle class: unknown'), nl,
    undo.

undo :- retract(yes(_)), fail.
undo :- retract(no(_)), fail.
undo.
