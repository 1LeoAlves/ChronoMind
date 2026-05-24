-- TABELAS DO BANCO --

-- Tabela de Autenticação dos usuários.
CREATE TABLE [User] (
	id INT IDENTITY(1,1) PRIMARY KEY,
	username VARCHAR(64) UNIQUE NOT NULL,
	password VARCHAR(16) NOT NULL,
	time_stamp DATETIME2 DEFAULT GETDATE(),
);

-- Registros dos tempos dos jogadores.
CREATE TABLE Record (
	id INT IDENTITY(1,1) PRIMARY KEY,
	id_user INT NOT NULL,
	game_record INT NOT NULL,
	time_stamp DATETIME2 DEFAULT GETDATE(),

	FOREIGN KEY (id_user) references [User](id),
);

-- Tabela do LeaderBoard.
CREATE TABLE Ranking(
	id INT IDENTITY(1,1) PRIMARY KEY,
	id_user INT NOT NULL,
	user_record INT NOT NULL,
	time_stamp DATETIME2 DEFAULT GETDATE(),
	
	FOREIGN KEY (id_user) references [User](id),
);

CREATE PROCEDURE PR_SINCY_RANK 
AS
BEGIN
	BEGIN TRY
		SET NOCOUNT ON;

		SELECT * FROM Ranking
		ORDER BY user_record;
	END TRY
	BEGIN CATCH
		
	END CATCH
END
GO

ALTER PROCEDURE PR_SINCY_RANK 
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        -- 1. Limpa o ranking antigo para recalcular as posições atuais
        DELETE FROM Ranking;

        -- 2. Descobre o MENOR tempo de cada usuário e insere ordenadamente no Ranking
        INSERT INTO Ranking (id_user, user_record, time_stamp)
        SELECT 
            id_user, 
            MIN(game_record) AS menor_tempo,
            GETDATE()
        FROM Record
        GROUP BY id_user
        ORDER BY MIN(game_record) ASC; -- Garante a inserção ordenada pelo menor tempo

        COMMIT TRANSACTION;

        -- 3. Retorna os dados mastigados para o seu app em C (com o nome do jogador!)
        SELECT 
            R.id,
            U.username,
            R.user_record,
            R.time_stamp
        FROM Ranking R
        INNER JOIN [User] U ON R.id_user = U.id
        ORDER BY R.user_record ASC;

    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0
            ROLLBACK TRANSACTION;
            
        -- Opcional: Propaga o erro para o C saber que algo falhou
        THROW;
    END CATCH
END
GO