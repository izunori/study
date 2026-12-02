; Reference: https://www.shido.info/lisp/callcc.html
(define print (lambda x (begin (display x) (newline))))
(define mul (lambda (x y) (begin (display "mul,") (print (* x y)) (* x y))))
(define prod
  (lambda (ls)
    (call/cc
      (lambda (cc)
        (begin (print ls)
               (if (null? ls)
                 1
                 (let ((x (car ls)))
                   (if (= 0 x)
                     (begin (print "find 0") (cc 0))                           ;(2)-a
                     (mul x (prod (cdr ls)))
                     )
                   )
                 )
          )
        )))
  )

; Reference: http://www.stdio.h.kyoto-u.ac.jp/jugyo1/scheme/SchemeNotes/continuation.html
(define-syntax print (syntax-rules () ((_ x) (begin (display x)(newline))))) ; 出力用
(define mul (lambda (x y) (begin (display "mul:") (print (* x y)) (* x y)))) ; ログ付き掛け算
(define (prod x)
  (call/cc (lambda (cc) ; call/cc!
    (letrec (
      (_prod (lambda (y) (print y)
        (let (
          (result
            (cond
              ((null? y) (begin (print "at end") 1))
              ((= (car y) 0) (begin (print "find 0") (cc 0)))
              (#t (mul (car y) (_prod (cdr y))))
              )))
          result))))
      (_prod x)))))

(print "# (1,2,3,4,5)")
(define v '(1 2 3 4 5))
(print (prod v))
(print "# (1,2,3,0,5)")
(define v '(1 2 3 0 5))
(print (prod v))
