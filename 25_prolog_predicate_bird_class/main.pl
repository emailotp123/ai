:- dynamic yes/1, no/1.

ask(Q) :-
    yes(Q), !.
ask(Q) :-
    no(Q), !, fail.
ask(Q) :-
    write('Do you have '), write(Q), write('? (yes/no): '),
    read(Ans), nl,
    (Ans == yes -> assertz(yes(Q)); assertz(no(Q)), fail).

class(flying_bird) :-
    ask(has_feathers),
    ask(lays_eggs),
    ask(can_fly).

class(water_bird) :-
    ask(has_feathers),
    ask(lays_eggs),
    ask(swims).

class(flightless_bird) :-
    ask(has_feathers),
    ask(lays_eggs).

identify :-
    class(C), !,
    write('Bird class: '), write(C), nl,
    undo.
identify :-
    write('Not a bird.'), nl,
    undo.

undo :- retract(yes(_)), fail.
undo :- retract(no(_)), fail.
undo.
