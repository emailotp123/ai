:- dynamic yes/1, no/1.

symptom(S) :-
    yes(S), !.

symptom(S) :-
    no(S), !, fail.

symptom(S) :-
    write('Do you have '), write(S), write('? (yes/no): '),
    read(Response), nl,
    (Response == yes -> assertz(yes(S)); assertz(no(S)), fail).

disease(flu) :-
    symptom(fever),
    symptom(cough),
    symptom(headache).

disease(cold) :-
    symptom(sneezing),
    symptom(cough).

disease(malaria) :-
    symptom(fever),
    symptom(headache).

diagnose(D) :-
    disease(D), !.
diagnose(unknown).

start :-
    diagnose(D),
    write('Disease: '), write(D), nl,
    undo.

undo :- retract(yes(_)), fail.
undo :- retract(no(_)), fail.
undo.
