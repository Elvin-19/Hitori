TARGET=report
LATEXFLAGS= -interaction=nonstopmode -pdf -f

all: $(TARGET).tex
	@latexmk ${LATEXFLAGS} ${TARGET}.tex
	@latexmk -c

# Nettoyer les fichiers temporaires
clean:
	@latexmk -c
	@rm -f *.pdf