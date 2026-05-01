:- dynamic yes/1, no/1.

ask(Q) :-
    yes(Q), !.
ask(Q) :-
    no(Q), !, fail.
ask(Q) :-
    write('Do you have '), write(Q), write('? (yes/no): '),
    read(Ans), nl,
    (Ans == yes -> assertz(yes(Q)); assertz(no(Q)), fail).

role(programmer) :-
    ask(c_skill),
    ask(python_skill).

role(data_analyst) :-
    ask(python_skill),
    ask(sql_skill).

role(web_developer) :-
    ask(html_skill),
    ask(sql_skill).

role(network_admin) :-
    ask(networking_skill).

suggest :-
    findall(R, role(R), List),
    (List = [] ->
        write('No strong match.')
    ;
        write('Recommended roles: '), write(List)
    ),
    nl,
    undo.

undo :- retract(yes(_)), fail.
undo :- retract(no(_)), fail.
undo.
