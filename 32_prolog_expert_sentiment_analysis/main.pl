:- dynamic yes/1, no/1.

positive_word(good).
positive_word(great).
positive_word(happy).
positive_word(love).
positive_word(excellent).
positive_word(nice).
positive_word(amazing).

negative_word(bad).
negative_word(sad).
negative_word(hate).
negative_word(terrible).
negative_word(awful).
negative_word(poor).
negative_word(angry).

count_pos([], 0).
count_pos([H|T], N) :-
    positive_word(H),
    count_pos(T, N1),
    N is N1 + 1.
count_pos([H|T], N) :-
    \+ positive_word(H),
    count_pos(T, N).

count_neg([], 0).
count_neg([H|T], N) :-
    negative_word(H),
    count_neg(T, N1),
    N is N1 + 1.
count_neg([H|T], N) :-
    \+ negative_word(H),
    count_neg(T, N).

sentiment(Words, positive, P, N) :-
    count_pos(Words, P),
    count_neg(Words, N),
    P > N.

sentiment(Words, negative, P, N) :-
    count_pos(Words, P),
    count_neg(Words, N),
    N > P.

sentiment(Words, neutral, P, N) :-
    count_pos(Words, P),
    count_neg(Words, N),
    P =:= N.

start :-
    write('Enter a list of words (e.g., [good,day]): '),
    read(Words), nl,
    sentiment(Words, S, P, N),
    write('Sentiment: '), write(S), nl,
    write('Positive: '), write(P), write(' Negative: '), write(N), nl.
