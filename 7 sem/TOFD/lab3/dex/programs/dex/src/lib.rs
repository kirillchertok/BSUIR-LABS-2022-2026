use anchor_lang::prelude::*;
use anchor_spl::token::{self, Mint, Token, TokenAccount, Transfer};
use anchor_spl::associated_token::AssociatedToken;

declare_id!("7n3vyyVwikFJ63F4mR1sox1wWjq1eghLsfPeQkyBVXVB");

#[program]
pub mod dex {
    use super::*;

    pub fn initialize(
        ctx: Context<Initialize>,
        price_numerator: u64,
        price_denominator: u64,
    ) -> Result<()> {
        let pool = &mut ctx.accounts.pool;

        pool.mint_a = ctx.accounts.mint_a.key();
        pool.mint_b = ctx.accounts.mint_b.key();
        pool.price_numerator = price_numerator;
        pool.price_denominator = price_denominator;
        pool.bump = ctx.bumps.pool;

        Ok(())
    }


    pub fn buy(ctx: Context<Buy>, amount_b: u64) -> Result<()> {
        let pool = &ctx.accounts.pool;

        let amount_a = (amount_b as u128)
            .checked_mul(pool.price_denominator as u128)
            .ok_or(error!(DexError::MathOverflow))?
            .checked_div(pool.price_numerator as u128)
            .ok_or(error!(DexError::MathOverflow))? as u64;

        let cpi_ctx_b = CpiContext::new(
            ctx.accounts.token_program.to_account_info(),
            Transfer {
                from: ctx.accounts.user_ata_b.to_account_info(),
                to: ctx.accounts.pool_ata_b.to_account_info(),
                authority: ctx.accounts.user.to_account_info(),
            },
        );
        token::transfer(cpi_ctx_b, amount_b)?;

        let seeds = &[
            b"pool",
            pool.mint_a.as_ref(),
            pool.mint_b.as_ref(),
            &[pool.bump],
        ];
        let signer = &[&seeds[..]];

        let cpi_ctx_a = CpiContext::new_with_signer(
            ctx.accounts.token_program.to_account_info(),
            Transfer {
                from: ctx.accounts.pool_ata_a.to_account_info(),
                to: ctx.accounts.user_ata_a.to_account_info(),
                authority: ctx.accounts.pool.to_account_info(),
            },
            signer,
        );
        token::transfer(cpi_ctx_a, amount_a)?;
        Ok(())
    }

    pub fn sell(ctx: Context<Sell>, amount_a: u64) -> Result<()> {
        let pool = &ctx.accounts.pool;

        let amount_b = (amount_a as u128)
            .checked_mul(pool.price_numerator as u128)
            .ok_or(error!(DexError::MathOverflow))?
            .checked_div(pool.price_denominator as u128)
            .ok_or(error!(DexError::MathOverflow))? as u64;

        let cpi_ctx_a = CpiContext::new(
            ctx.accounts.token_program.to_account_info(),
            Transfer {
                from: ctx.accounts.user_ata_a.to_account_info(),
                to: ctx.accounts.pool_ata_a.to_account_info(),
                authority: ctx.accounts.user.to_account_info(),
            },
        );
        token::transfer(cpi_ctx_a, amount_a)?;

        let seeds = &[
            b"pool",
            pool.mint_a.as_ref(),
            pool.mint_b.as_ref(),
            &[pool.bump],
        ];
        let signer = &[&seeds[..]];

        let cpi_ctx_b = CpiContext::new_with_signer(
            ctx.accounts.token_program.to_account_info(),
            Transfer {
                from: ctx.accounts.pool_ata_b.to_account_info(),
                to: ctx.accounts.user_ata_b.to_account_info(),
                authority: ctx.accounts.pool.to_account_info(),
            },
            signer,
        );
        token::transfer(cpi_ctx_b, amount_b)?;
        Ok(())
    }
}

#[account]
pub struct Pool {
    pub mint_a: Pubkey,
    pub mint_b: Pubkey,
    pub price_numerator: u64,
    pub price_denominator: u64,
    pub bump: u8,
}

#[derive(Accounts)]
#[instruction(price_numerator: u64, price_denominator: u64)]
pub struct Initialize<'info> {
    #[account(
        init,
        payer = initializer,
        space = 8 + 32 * 2 + 8 * 2 + 1,
        seeds = [b"pool", mint_a.key().as_ref(), mint_b.key().as_ref()],
        bump
    )]
    pub pool: Account<'info, Pool>,

    #[account(mut)]
    pub initializer: Signer<'info>,

    pub mint_a: Account<'info, Mint>,
    pub mint_b: Account<'info, Mint>,

    #[account(
        init_if_needed,
        payer = initializer,
        associated_token::mint = mint_a,
        associated_token::authority = pool
    )]
    pub pool_ata_a: Account<'info, TokenAccount>,

    #[account(
        init_if_needed,
        payer = initializer,
        associated_token::mint = mint_b,
        associated_token::authority = pool
    )]
    pub pool_ata_b: Account<'info, TokenAccount>,

    pub token_program: Program<'info, Token>,
    pub associated_token_program: Program<'info, AssociatedToken>,
    pub system_program: Program<'info, System>,
    pub rent: Sysvar<'info, Rent>,
}

#[derive(Accounts)]
pub struct Buy<'info> {
    #[account(mut, seeds = [b"pool", pool.mint_a.as_ref(), pool.mint_b.as_ref()], bump = pool.bump)]
    pub pool: Account<'info, Pool>,

    #[account(mut)]
    pub user: Signer<'info>,

    #[account(mut)]
    pub pool_ata_a: Account<'info, TokenAccount>,
    #[account(mut)]
    pub pool_ata_b: Account<'info, TokenAccount>,

    #[account(mut)]
    pub user_ata_a: Account<'info, TokenAccount>,
    #[account(mut)]
    pub user_ata_b: Account<'info, TokenAccount>,

    pub token_program: Program<'info, Token>,
}

#[derive(Accounts)]
pub struct Sell<'info> {
    #[account(mut, seeds = [b"pool", pool.mint_a.as_ref(), pool.mint_b.as_ref()], bump = pool.bump)]
    pub pool: Account<'info, Pool>,

    #[account(mut)]
    pub user: Signer<'info>,

    #[account(mut)]
    pub pool_ata_a: Account<'info, TokenAccount>,
    #[account(mut)]
    pub pool_ata_b: Account<'info, TokenAccount>,

    #[account(mut)]
    pub user_ata_a: Account<'info, TokenAccount>,
    #[account(mut)]
    pub user_ata_b: Account<'info, TokenAccount>,

    pub token_program: Program<'info, Token>,
}

#[error_code]
pub enum DexError {
    #[msg("Math overflow")]
    MathOverflow,
    #[msg("Invalid bump")]
    InvalidBump,
}
